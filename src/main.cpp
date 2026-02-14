#include "../include/Blockchain.h"
#include "../include/SimpleServer.h"
#include <ctime>
#include <iostream>


int main() {
  Blockchain btc;
  int port = 8080;

  // Create genesis block transaction just to have some data
  btc.addTransaction(Transaction("Satoshi", "Alice", 10.0, std::time(nullptr)));
  btc.minePendingTransactions("Miner1");

  SimpleServer server(btc, port);
  server.start();
  return 0;
}
