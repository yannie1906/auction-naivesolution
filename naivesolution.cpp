#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include "server_client.h"

class NaiveAuctionServer : public Server {
private:
    struct Auction {
        int id;
        std::string productName;
        long long currentPrice;
        int highestBidderId;
        bool isActive;
        std::vector<Client*> registeredClients;

        Auction(int auctionId, const std::string& name, long long initPrice)
            : id(auctionId), productName(name), currentPrice(initPrice),
              highestBidderId(-1), isActive(true) {}
    };
    std::vector<Auction> auctions;

    Auction* findAuction(int auctionId) {
        for (auto& auction : auctions) {
            if (auction.id == auctionId) {
                return &auction;
            }
        }
        return nullptr;
    }
    // Naive approach: Manually notify all clients
    void notifyAllClients(int auctionId, const std::string& message) {
        Auction* auction = findAuction(auctionId);
        if (auction == nullptr) return;

        for (Client* client : auction->registeredClients) {
            if (client != nullptr) {
                client->receiveNotification(auctionId, message, auction->currentPrice);
            }
        }
    }
public:
    ~NaiveAuctionServer() override = default;

    int createAuction(const std::string& productName, long long initPrice) override {
        int newAuctionId = auctionIdCounter++;
        auctions.push_back(Auction(newAuctionId, productName, initPrice));
        std::cout << "[Server] Tao phien dau gia thu " << newAuctionId + 1 << ": " 
                  << productName << " (Gia khoi diem: " << initPrice << ")\n";
        return newAuctionId;
    }

    /**
     * Registers a client to receive updates for a specific auction.
     *
     * @param auctionId The auction to monitor
     * @param client Pointer to the client/bidder to register (must not be nullptr)
     */
    void registerClient(int auctionId, Client* client) override {
        Auction* auction = findAuction(auctionId);
        if (auction == nullptr || client == nullptr) return;
        auction->registeredClients.push_back(client);
        std::cout << "[Server] Khach hang thu " << client->getClientId() 
                  << " (" << client->getName() << ") dang ky tham gia phien dau gia thu " 
                  << auctionId + 1 << "\n";
    }

    /**
     * Unregisters a client from receiving updates for a specific auction.
     *
     * @param auctionId The auction to stop monitoring
     * @param client Pointer to the client/bidder to unregister (must not be nullptr)
     */
    void unregisterClient(int auctionId, Client* client) override {
        Auction* auction = findAuction(auctionId);
        if (auction == nullptr || client == nullptr) return;

        auto& clients = auction->registeredClients;
        clients.erase(std::remove(clients.begin(), clients.end(), client), clients.end());
        
        std::cout << "[Server] Khach hang thu " << client->getClientId() 
            << " huy dang ky tham gia phien dau gia thu " << auctionId + 1 << "\n";
    }

    /**
     * Processes a bid placed by a client.
     * This triggers notification logic.
     *
     * @param auctionId The auction receiving the bid
     * @param clientId The bidder's ID
     * @param bidAmount The bid amount
     * @return true if bid was successful, false otherwise
     */
    bool processBid(int auctionId, int clientId, long long bidAmount) override {
        Auction* auction = findAuction(auctionId);
        if (!auction) return false;
        if (!auction->isActive) {
            std::cout << "[Server] Phien dau gia thu " << auctionId + 1 << " da dong\n";
            return false;
        }
        if (bidAmount <= auction->currentPrice) {
            std::cout << "[Server] Khach hang thu " << clientId << " dua ra gia khong thanh cong phien so " 
                << auctionId + 1 << " voi so tien " << bidAmount << " VND\n";
            return false;
        }
        auction->currentPrice = bidAmount;
        auction->highestBidderId = clientId;

        std::cout << "[Server] Chap nhan gia moi cho phien dau gia thu " << auctionId + 1
                << ": " << bidAmount << " boi khach hang thu " << clientId << "\n";

        // Naive approach: Directly notify all registered clients
        std::string message = "Gia cao nhat: " + std::to_string(bidAmount) + 
                            " boi nguoi dau gia thu " + std::to_string(clientId);
        notifyAllClients(auctionId, message);

        return true;
    }

    /**
     * Gets the current highest bid for an auction.
     *
     * @param auctionId The auction to query
     * @return The current highest bid price
     */
    long long getCurrentPrice(int auctionId) override {
        Auction* auction = findAuction(auctionId);
        if (!auction) {
            return 0;
        }
        else return auction->currentPrice;
    }

    /**
     * Closes an auction and notifies all registered clients.
     *
     * @param auctionId The auction to close
     */
    void closeAuction(int auctionId) override {
        Auction* auction = findAuction(auctionId);
        if (auction == nullptr) return;

        auction->isActive = false;

        std::string message = "Phien dau gia dong. ";
        if (auction->highestBidderId != -1) {
            message += "Nguoi dau gia thanh cong: Khach hang thu " + std::to_string(auction->highestBidderId) +
                      " voi so tien " + std::to_string(auction->currentPrice);
        } else {
            message += "Khong co khach hang nao ra gia";
        }

        std::cout << "[Server] Dong phien dau gia thu " << auctionId + 1 << "\n";
        notifyAllClients(auctionId, message);
    }
};

class NaiveBidder : public Client {
private:
    NaiveAuctionServer* server;
public:
    NaiveBidder(const std::string& clientName, NaiveAuctionServer* auctionServer)
    : Client(clientName), server(auctionServer) {}

    void receiveNotification(int auctionId, const std::string& message, long long currentPrice) {
        std::cout << "[Khach hang thu " << clientId << " - " << name << "] "
                  << "Thong bao cho phien dau gia thu " << auctionId + 1<< ": "
                  << message << " (Gia hien tai: " << currentPrice << ")\n";
    }

    /**
     * Gets the unique identifier for this client/bidder.
     *
     * @return Client's unique ID (starts from 1)
     */
    
    void placeBid(int auctionId, long long bidAmount) {
         std::cout << "[Khach hang thu " << clientId << " - " << name << "] "
                  << "No luc dua ra gia " << bidAmount 
                  << " o phien dau gia thu " << auctionId + 1 << "\n";
        
        // Direct call to server - tight coupling
        if (server != nullptr) {
            server->processBid(auctionId, clientId, bidAmount);
        }
    }
};

