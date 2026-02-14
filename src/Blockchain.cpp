#include "../include/Blockchain.h"
#include <ctime>
#include <iostream>

Blockchain::Blockchain() {
  Block genesis = createGenesisBlock();
  chain.emplace_back(genesis);
  difficulty = 4; // Difficulty can be adjusted
  miningReward = 50.0;
  updateLedger(genesis);
}

Block Blockchain::createGenesisBlock() {
  std::vector<Transaction> txs;
  txs.emplace_back("System", "Satoshi", 100.0, std::time(nullptr));
  return Block(0, txs, 0, "0");
}

Block Blockchain::getLastBlock() const { return chain.back(); }

void Blockchain::addTransaction(Transaction tx) {
  if (tx.sender.empty() || tx.receiver.empty()) {
    std::cerr << "Invalid transaction details" << std::endl;
    return;
  }

  if (tx.amount <= 0) {
    std::cerr << "Transaction amount must be positive" << std::endl;
    return;
  }

  // Check balance if not genesis/coinbase (simplified here)
  if (tx.sender != "System" && getBalance(tx.sender) < tx.amount) {
    std::cerr << "Insufficient funds for " << tx.sender << std::endl;
    return;
  }

  mempool.push_back(tx);
}

void Blockchain::minePendingTransactions(std::string minerAddress) {
  // Add reward transaction for miner
  mempool.emplace_back("System", minerAddress, miningReward,
                       std::time(nullptr));

  Block newBlock(chain.size(), mempool, std::time(nullptr),
                 getLastBlock().hash);
  newBlock.mineBlock(difficulty);

  std::cout << "Block successfully mined!" << std::endl;
  chain.push_back(newBlock);

  updateLedger(newBlock);

  mempool.clear();
}

void Blockchain::updateLedger(const Block &block) {
  for (const auto &tx : block.transactions) {
    if (tx.sender != "System") {
      ledger[tx.sender] -= tx.amount;
    }
    ledger[tx.receiver] += tx.amount;
  }
}

double Blockchain::getBalance(std::string address) {
  if (ledger.find(address) == ledger.end()) {
    return 0.0;
  }
  return ledger[address];
}

bool Blockchain::isChainValid() {
  for (size_t i = 1; i < chain.size(); i++) {
    const Block &currentBlock = chain[i];
    const Block &prevBlock = chain[i - 1];

    if (currentBlock.hash != currentBlock.calculateHash()) {
      std::cout << "Chain Invalid: Block " << i << " hash mismatch"
                << std::endl;
      return false;
    }

    if (currentBlock.prevHash != prevBlock.hash) {
      std::cout << "Chain Invalid: Block " << i << " previous hash mismatch"
                << std::endl;
      return false;
    }
  }
  return true;
}

const std::vector<Block> &Blockchain::getChain() const { return chain; }
