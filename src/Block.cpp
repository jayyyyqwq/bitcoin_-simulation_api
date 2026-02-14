#include "../include/Block.h"
#include "../include/SHA256.h"
#include <iostream>
#include <sstream>


Block::Block(int idx, std::vector<Transaction> txs, long long time,
             std::string prev)
    : index(idx), transactions(txs), timestamp(time), prevHash(prev), nonce(0) {
  hash = calculateHash();
}

std::string Block::calculateHash() const {
  std::stringstream ss;
  ss << index << timestamp << prevHash << nonce;
  for (const auto &tx : transactions) {
    ss << tx.hash;
  }
  return SHA256::hash(ss.str());
}

void Block::mineBlock(int difficulty) {
  std::string target(difficulty, '0');
  while (hash.substr(0, difficulty) != target) {
    nonce++;
    hash = calculateHash();
  }
  std::cout << "Block mined: " << hash << std::endl;
}
