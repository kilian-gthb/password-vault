# 🔐 CLI Password Vault (Work in Progress)

![Status](https://img.shields.io/badge/Status-In_Progress-green)
![Phase 1](https://img.shields.io/badge/Phase_1-Completed-brightgreen)
![Phase 2](https://img.shields.io/badge/Phase_2-Planned-lightgrey)
![Phase 3](https://img.shields.io/badge/Phase_3-Planned-lightgrey)
![Phase 4](https://img.shields.io/badge/Phase_4-Future-blue)
![Language](https://img.shields.io/badge/Language-C-blue)

A command-line password manager and vault written in C. 
The goal of this personal project is to practice dynamic memory management, file handling in C, and basic encryption concepts to secure sensitive data.

**Current status:** Phase 1 completed · Next up: Phase 2 (generator hardening & file persistence).

## 🎯 Planned Features

- [x] **Credential Management (CRUD):** Add, view, search, update, and delete login/password pairs in memory (case-insensitive lookup, duplicate protection).
- [x] **Password Generator (v1):** Random password generation via `getrandom()` with customizable length and character sets.
- [ ] **Local Storage:** Persistent data storage in a local file.
- [ ] **Security:** Master password protection on startup and file encryption so stored data cannot be read clearly.


## 🗺️ Roadmap

### Phase 1: Core & CLI Interface ✅
- [x] Modular architecture (`input`, `generator`, `vault`, `cli`, `main`) with standalone headers and explicit status enums
- [x] In-memory credential management (add, list, update, delete) with `Ctrl+D` and Valgrind-verified memory safety
- [x] Password generator CLI integration (`strtol` validation, temporary buffer before overwrite)

### Phase 2: Generator Hardening & File Persistence
- [ ] Guarantee at least one character per selected category, Fisher-Yates shuffle, and modulo bias elimination
- [ ] Design `storage.h` / `storage.c` and read/write credentials to a local file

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