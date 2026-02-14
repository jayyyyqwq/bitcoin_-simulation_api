#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include "Block.h"
#include <map>
#include <vector>


class Blockchain {
public:
  Blockchain();

  void addTransaction(Transaction tx);
  void minePendingTransactions(std::string minerAddress);
  double getBalance(std::string address);
  bool isChainValid();
  const std::vector<Block> &getChain() const;

private:
  std::vector<Block> chain;
  std::vector<Transaction> mempool;
  std::map<std::string, double> ledger;
  int difficulty;
  double miningReward;

  Block createGenesisBlock();
  Block getLastBlock() const;
  void updateLedger(const Block &block);
};

#endif // BLOCKCHAIN_H
