#ifndef BLOCK_H
#define BLOCK_H

#include "Transaction.h"
#include <string>
#include <vector>


class Block {
public:
  int index;
  std::vector<Transaction> transactions;
  long long timestamp;
  std::string prevHash;
  std::string hash;
  long long nonce;

  Block(int idx, std::vector<Transaction> txs, long long time,
        std::string prev);

  std::string calculateHash() const;
  void mineBlock(int difficulty);
};

#endif // BLOCK_H
