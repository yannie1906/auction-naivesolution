#include "server_client.h"
#include "naivesolution.cpp"

int main() {
    NaiveAuctionServer server;

    int auction1 = server.createAuction("Binh co 1950", 110000000);
    int auction2 = server.createAuction("Day chuyen kim cuong phien ban gioi han", 500000);

    NaiveBidder qanle("Quan Le", &server);
    NaiveBidder ynhi("Yen Nhi", &server);
    NaiveBidder tvy("Vy", &server);

    server.registerClient(auction1, &qanle);
    server.registerClient(auction1, &ynhi);
    server.registerClient(auction1, &tvy);
    
    server.registerClient(auction2, &tvy);
    server.registerClient(auction2, &ynhi);

    std::cout << "\nBat dau dau gia: " << auction1 + 1 << std::endl;
    qanle.placeBid(auction1, 200000000);
    ynhi.placeBid(auction1, 1000000000);
    tvy.placeBid(auction1, 550000000);

    std::cout << "\nYen Nhi roi khoi phien dau gia " << auction1 + 1 << "\n";
    server.unregisterClient(auction1, &ynhi);

    std::cout << "\nQuan Le dat gia moi " << auction1 + 1 << "\n";
    qanle.placeBid(auction1, 1500000000);

    std::cout << "\n Dong phien dau gia " << auction1 + 1 << "\n";
    server.closeAuction(auction1);

    std::cout << "\nThu dat gia sau khi dong\n";
    tvy.placeBid(auction1, 2000000000);

    std::cout << "\nHoat dong dau gia " << auction2 + 1 << " \n";
    tvy.placeBid(auction2, 510000);
    qanle.placeBid(auction2, 550000);
    
    std::cout << "\nDong phien dau gia " << auction2 + 1 << " \n";
    server.closeAuction(auction2);

    return 0;
}