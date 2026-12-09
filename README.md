# 🔐 CLI Password Vault (Work in Progress)

![Status](https://img.shields.io/badge/Status-In_Progress-green)
![Language](https://img.shields.io/badge/Language-C-blue)

A command-line password manager and vault written in C. 
The goal of this personal project is to practice dynamic memory management, file handling in C, and basic encryption concepts to secure sensitive data.


## 🎯 Planned Features

- **Credential Management (CRUD):** Add, view, search, update, and delete login/password pairs.
- **Password Generator:** Generate random passwords with customizable length and character types (uppercase, lowercase, numbers, special characters).
- **Local Storage:** Persistent data storage in a local file.
- **Security:** Master password protection on startup and file encryption so stored data cannot be read clearly.


## 🗺️ Roadmap

### Phase 1: Core & CLI Interface (In Progress)
- [ ] Project architecture setup (`src/`, `include/`, `Makefile`, etc.)
- [ ] In-memory credential management (Add, view, update, delete)
- [ ] Random password generator integration

### Phase 2: File Persistence
- [ ] Reading and writing credentials to a local file

### Phase 3: Encryption & Security
- [ ] Master password prompt at startup
- [ ] Data encryption before writing to the file and decryption on read

### Phase 4: Web Evolution (Future)
- [ ] Web interface to interact with the password manager from a browser


## 🛠️ Build & Run


```bash
# Clone the repository
git clone https://github.com/kilian-gthb/password-vault.git

cd password-vault

# Build
make

# Run
./vault
```