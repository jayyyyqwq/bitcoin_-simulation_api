# Understanding Blockchain: A C++ Deep Dive 🚀

As a Full Stack Developer, I've often interacted with blockchains through high-level libraries like Web3.js or Ethers.js. However, the internal mechanics always felt a bit like magic. 

**This project is my journey to demystify that magic by building a blockchain engine from scratch using C++.**

## 🎯 Project Goals

The objective wasn't to build the next Bitcoin, but to understand **how** a blockchain works by implementing its core components manually.

- **Move beyond APIs**: Instead of calling `sendTransaction`, I implemented the data structure that *makes* a transaction valid.
- **Understand "Mining"**: I wrote the Proof-of-Work algorithm to see exactly how difficulty and nonces secure the network.
- **Data Integrity**: I implemented SHA-256 hashing to understand how blocks are cryptographically linked.

## 🧠 Key Learnings

### 1. The Blockchain is just a Fancy Linked List
Coming from a web background, I realized a blockchain is essentially a linked list where each node (Block) contains the hash of the previous node.
- **Immutable Links**: If you change *one byte* in Block #10, its hash changes. This breaks the link to Block #11, invalidating the entire chain forward.
- **Implementation**: See `Block::calculateHash()` and `Blockchain::isChainValid()`.

### 2. Proof-of-Work is Simple Math, Big Implications
"Mining" isn't finding diamonds; it's finding a number (`nonce`).
- The rule: `Hash(BlockData + Nonce) < Target`
- The engine increments the nonce millions of times until the hash starts with enough zeros (e.g., `0000...`).
- This proves computational work was done, securing the network against spam and rewriting history.

### 3. State Management (The Ledger)
In a full-stack app, we trust the database. Here, the "database" is derived from the history of all transactions.
- I implemented a system where account balances are calculated by replaying valid transactions, ensuring no one can spend what they don't have.

### 4. Low-Level Control with C++
Using C++ forced me to think about memory and data types precisely.
- I built a custom **SHA-256** implementation to avoid heavy external dependencies.
- I created a raw **TCP Server** (using Winsock) to handle HTTP requests, giving me a deeper appreciation for how servers like Express or Flask work under the hood.

## 🛠️ Technical Features
- [x] **Custom SHA-256 Hashing**: No external crypto libraries.
- [x] **Proof-of-Work Mining**: Adjustable difficulty.
- [x] **Mempool**: Transactions wait here before being mined.
- [x] **REST API**: Interact with the node via HTTP (GET/POST).
- [x] **Validation Engine**: Verifies chain integrity on startup or request.

## 🚀 How to Run

### prerequisites
- C++ Compiler (g++ / MSVC)
- Windows (uses Winsock) for the server

### Build & Run
1.  Navigate to the project directory:
    ```bash
    cd c:/webtime/btc_interface
    ```
2.  Compile the engine:
    ```bash
    g++ -std=c++17 src/main.cpp src/Blockchain.cpp src/Block.cpp src/SHA256.cpp src/SimpleServer.cpp -o BlockchainEngine.exe -lws2_32
    ```
3.  Start the node:
    ```bash
    ./BlockchainEngine.exe
    ```
    *The server will start on port 8080.*

###  Interact via API
You can use `curl` or Postman to interact with your running node.

- **Mine a Block** (Trigger PoW): `GET /mine`
- **View Chain**: `GET /chain`
- **Send Transaction**: `POST /transaction` (Body: `Sender:Receiver:Amount`)
- **Check Balance**: `GET /balance?address=Alice`

---
*Built with ❤️ and C++ to learn the fundamentals of Blockchain technology.*
