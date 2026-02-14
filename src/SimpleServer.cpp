#include "../include/SimpleServer.h"
#include <ctime>
#include <iostream>
#include <sstream>
#include <vector>


SimpleServer::SimpleServer(Blockchain &chain, int p)
    : blockchain(chain), port(p) {
  WSADATA wsaData;
  WSAStartup(MAKEWORD(2, 2), &wsaData);
}

void SimpleServer::start() {
  serverSocket = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in serverAddr;
  serverAddr.sin_family = AF_INET;
  serverAddr.sin_addr.s_addr = INADDR_ANY;
  serverAddr.sin_port = htons(port);

  bind(serverSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr));
  listen(serverSocket, 5);

  std::cout << "Server started on port " << port << std::endl;

  while (true) {
    SOCKET clientSocket = accept(serverSocket, NULL, NULL);
    handleClient(clientSocket);
  }
}

void SimpleServer::handleClient(SOCKET clientSocket) {
  char buffer[4096];
  int bytesReceived = recv(clientSocket, buffer, 4096, 0);
  if (bytesReceived > 0) {
    std::string request(buffer, bytesReceived);
    std::string response = processRequest(request);

    std::string httpResponse =
        "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\n\r\n" + response;
    send(clientSocket, httpResponse.c_str(), httpResponse.length(), 0);
  }
  closesocket(clientSocket);
}

std::string SimpleServer::processRequest(const std::string &request) {
  std::stringstream ss(request);
  std::string method, path;
  ss >> method >> path;

  if (method == "GET") {
    if (path == "/chain") {
      return chainToJson();
    } else if (path == "/mine") {
      blockchain.minePendingTransactions("Miner1"); // Default miner
      return "{\"message\": \"Block mined successfully\"}";
    } else if (path.find("/balance") == 0) {
      size_t pos = path.find("address=");
      if (pos != std::string::npos) {
        std::string address = path.substr(pos + 8);
        double balance = blockchain.getBalance(address);
        return "{\"address\": \"" + address +
               "\", \"balance\": " + std::to_string(balance) + "}";
      }
    }
  } else if (method == "POST") {
    if (path == "/transaction") {
      // Very basic parsing for demo purposes
      // Expecting format: sender:receiver:amount
      size_t bodyPos = request.find("\r\n\r\n");
      if (bodyPos != std::string::npos) {
        std::string body = request.substr(bodyPos + 4);
        std::stringstream bodySS(body);
        std::string segment;
        std::vector<std::string> parts;
        while (std::getline(bodySS, segment, ':')) {
          parts.push_back(segment);
        }
        if (parts.size() == 3) {
          blockchain.addTransaction(Transaction(
              parts[0], parts[1], std::stod(parts[2]), std::time(nullptr)));
          return "{\"message\": \"Transaction added to mempool\"}";
        }
      }
    }
  }

  return "{\"error\": \"Invalid request\"}";
}

// JSON Helper implementations manually constructed
std::string SimpleServer::chainToJson() {
  std::string json = "[";
  const auto &chain = blockchain.getChain();
  for (size_t i = 0; i < chain.size(); ++i) {
    json += blockToJson(chain[i]);
    if (i < chain.size() - 1)
      json += ",";
  }
  json += "]";
  return json;
}

std::string SimpleServer::blockToJson(const Block &block) {
  std::stringstream ss;
  ss << "{"
     << "\"index\": " << block.index << ","
     << "\"timestamp\": " << block.timestamp << ","
     << "\"prevHash\": \"" << block.prevHash << "\","
     << "\"hash\": \"" << block.hash << "\","
     << "\"nonce\": " << block.nonce << ","
     << "\"transactions\": " << txsToJson(block.transactions) << "}";
  return ss.str();
}

std::string SimpleServer::txsToJson(const std::vector<Transaction> &txs) {
  std::string json = "[";
  for (size_t i = 0; i < txs.size(); ++i) {
    json += txToJson(txs[i]);
    if (i < txs.size() - 1)
      json += ",";
  }
  json += "]";
  return json;
}

std::string SimpleServer::txToJson(const Transaction &tx) {
  std::stringstream ss;
  ss << "{"
     << "\"sender\": \"" << tx.sender << "\","
     << "\"receiver\": \"" << tx.receiver << "\","
     << "\"amount\": " << tx.amount << ","
     << "\"timestamp\": " << tx.timestamp << ","
     << "\"hash\": \"" << tx.hash << "\""
     << "}";
  return ss.str();
}
