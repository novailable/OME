#include "Ome.hpp"
#include "Parser.hpp"

#include <algorithm>

void run_all_tests();

inline std::string sanitize_fix(std::string msg) {
    std::string body(msg);
    std::replace(body.begin(), body.end(), '|', '\x01');

    std::string packet = "8=" + std::string("FIX.4.4") + '\x01' +
                         "9=" + std::to_string(body.size()) + '\x01' +
                         body;

    unsigned int sum = 0;
    for (unsigned char c : packet)
        sum += c;

    char chk[8];
    std::snprintf(chk, sizeof(chk), "10=%03u\x01", sum & 0xFFu);
    packet += chk;
    return packet;
}


Ome::Ome() : _server() {}

Ome::~Ome() {}

void    Ome::run()
{
    _server.run();
}

void    Ome::test_parser()
{
	
// Valid FIX 4.4 Logon (with '|' as delimiter, matching SOH = 0x01 when sanitized)
    std::string logon = "35=A|34=1|49=CLIENT1|56=YOUR_SERVER|52=20261227-11:20:00.000|98=0|108=30|",
                heartbeat = "35=0|34=2|49=CLIENT1|56=YOUR_SERVER|52=20261227-11:20:30.000",
                heartbeat112 = "35=0|34=3|49=CLIENT1|56=YOUR_SERVER|52=20261227-11:20:31.000|112=TEST_1|",
                testrequest = "35=1|34=4|49=CLIENT1|56=YOUR_SERVER|52=20261227-11:21:00.000|112=TEST_1|",
                resendrequest = "35=2|34=5|49=CLIENT1|56=YOUR_SERVER|52=20261227-11:21:10.000|7=2|16=0|",
                reject = "35=3|34=6|49=YOUR_SERVER|56=CLIENT1|52=20261227-11:21:11.000|45=5|371=54|372=D|373=5|58=Invalid Side",
                sequencereq = "35=4|34=2|49=CLIENT1|56=YOUR_SERVER|52=20261227-11:21:12.000|123=Y|36=5|",
                logout = "35=5|34=7|49=CLIENT1|56=YOUR_SERVER|52=20261227-11:22:00.000|58=Normal logout|";

    std::string limitbuy = "35=D|34=8|49=CLIENT1|56=YOUR_SERVER|52=20261227-11:22:10.000|11=ORD_1|55=BTCUSD|54=1|38=10|40=2|44=95000|60=20261227-11:22:10.000|",
                marketsell = "35=D|34=9|49=CLIENT1|56=YOUR_SERVER|52=20261227-11:22:15.000|11=ORD_2|55=BTCUSD|54=2|38=5|40=1|60=20261227-11:22:15.000|",
                ordercancel = "35=F|34=10|49=CLIENT1|56=YOUR_SERVER|52=20261227-11:22:20.000|11=CXL_1|41=ORD_1|55=BTCUSD|54=1|60=20261227-11:22:20.000|",
                executionrepot = "35=8|34=8|49=YOUR_SERVER|56=CLIENT1|52=20261227-11:22:10.001|37=1|11=ORD_1|17=EXEC_1|150=0|39=0|55=BTCUSD|54=1|38=10|151=10|14=0|6=0|";

    using namespace Fix;
    Parser  parser;

    Msg  fixmsg;
    size_t  readByte;
    switch (parser.try_extract(sanitize_fix(marketsell), readByte, fixmsg))
    {
        case Msg::Status::Complete:
            std::cout << "complete" << std::endl;
            std::cout << fixmsg.length << std::endl;
            break ;
        case Msg::Status::Incomplete:
            std::cout << "Incomplete" << std::endl;
            break;
        case Msg::Status::Corrupt:
            std::cout << "Corrupt" << std::endl;
            break ;
    }
}

static SPSCQueue<Order, 1024> g_queue;
static std::atomic<bool> g_producer_done{false};

static void producer()
{
    // A small hand-written sequence of orders designed to produce a
    // few visible trades plus some orders left resting in the book.
    std::vector<Order> orders = {
        {1, 100, "BTCUSD", Side::Sell, Type::Limit, 101, 50, 1}, // rests: bid 100 x10
        {2, 102, "BTCUSD", Side::Sell, Type::Limit, 102, 5, 0}, // rests: ask 102 x5  (no cross, 100 < 102)
        {3, 102, "BTCUSD", Side::Sell, Type::Limit, 102, 5, 0}, // crosses ask 102 -> trades 5 @102, ask emptied
        {4, 103, "BTCUSD", Side::Sell, Type::Limit, 99, 8, 4}, // crosses bid 100 -> trades 8 @100, bid 100 left qty 2
		{5, 104, "BTCUSD", Side::Sell, Type::Limit, 99, 5, 5}, // crosses remaining bid 100 x2 @100, rests ask 99 x18
       	{6, 105, "BTCUSD", Side::Buy, Type::Limit, 101, 2, 6} // crosses resting ask 99 -> trade 3 @99, ask 99 left 15
    };

    for (auto o : orders)
    {
        // spin until there's room -- queue is tiny here so this is
        // effectively instant, but this is the backpressure point
        // in a real system.
        while (!g_queue.push(o))
            std::this_thread::yield();
 
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    g_producer_done.store(true, std::memory_order_release);
}

static void	matcher()
{
	OrderBook book;
    Order order(0,0, "Placeholder", Side::Buy, Type::Limit, 0, 0, 0);
 
    for (;;)
    {
        if (g_queue.pop(order))
        {
			auto	order_ptr = std::make_shared<Order>(order);
			book.add(order_ptr);
            std::vector<Trade> trades = book.trades();
            for (const auto& t : trades)
            {
                std::cout << "TRADE: buy#" << t.buy_id
                          << " x sell#" << t.sell_id
                          << " qty=" << t.quantity
                          << " px=" << t.price << "\n";
            }
			book.clear_trades();
            continue;
        }
 
        // queue looked empty -- but only stop once we also know the
        // producer is finished AND we've drained whatever it pushed
        // right before setting the flag. acquire here pairs with the
        // producer's release store above.
        if (g_producer_done.load(std::memory_order_acquire))
        {
            if (!g_queue.pop(order)) // final drain check
                break;
			auto	order_ptr = std::make_shared<Order>(order);
			book.add(order_ptr);
            std::vector<Trade> trades = book.trades();
            for (const auto& t : trades)
            {
                std::cout << "TRADE: buy#" << t.buy_id
                          << " x sell#" << t.sell_id
                          << " quantity=" << t.quantity
                          << " px=" << t.price << "\n";
            }
            continue;
        }
 
        std::this_thread::yield();
    }
 
    std::cout << "\nFinal book state:\n";
    book.print_book();
}

void	Ome::test_engine()
{
	std::thread producer_thread(producer);
    std::thread matcher_thread(matcher);
 
    producer_thread.join();
    matcher_thread.join();
}