#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "SHA256.h"
#include <iostream>
#include <sstream>
#include <string>


struct Transaction {
  std::string sender;
  std::string receiver;
  double amount;
  long long timestamp;
  std::string hash;

  Transaction(std::string s, std::string r, double amt, long long t)
      : sender(s), receiver(r), amount(amt), timestamp(t) {
    hash = calculateHash();
  }

  std::string calculateHash() const {
    std::stringstream ss;
    ss << sender << receiver << amount << timestamp;
    return SHA256::hash(ss.str());
  }
};

#endif // TRANSACTION_H
