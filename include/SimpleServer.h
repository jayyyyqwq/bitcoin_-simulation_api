#ifndef SIMPLESERVER_H
#define SIMPLESERVER_H

#include "Blockchain.h"
#include <string>
#include <winsock2.h>


#pragma comment(lib, "ws2_32.lib")

class SimpleServer {
public:
  SimpleServer(Blockchain &chain, int port);
  void start();

private:
  Blockchain &blockchain;
  int port;
  SOCKET serverSocket;

  void handleClient(SOCKET clientSocket);
  std::string processRequest(const std::string &request);

  // Helpers for JSON serialization
  std::string chainToJson();
  std::string blockToJson(const Block &block);
  std::string txToJson(const Transaction &tx);
  std::string txsToJson(const std::vector<Transaction> &txs);
};

#endif // SIMPLESERVER_H
