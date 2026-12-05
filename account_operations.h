#pragma once

#include "bank.h"
#include <iostream>
#include <limits>
#include <memory>
#include <string>

template <typename Number>
bool readBankInput(const std::string& prompt, Number& value) {
    std::cout << prompt;
    if (std::cin >> value)
        return true;

    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Invalid numeric input.\n";
    return false;
}

class AccountOperation {
public:
    virtual ~AccountOperation() = default;
    virtual bool perform(bank& banking, int accountNumber, int amount,
                         int receiverAccountNumber = 0) const = 0;
};

class DepositOperation final : public AccountOperation {
public:
    bool perform(bank& banking, int accountNumber, int amount,
                 int = 0) const override {
        return banking.deposit(accountNumber, amount);
    }
};

class WithdrawalOperation final : public AccountOperation {
public:
    bool perform(bank& banking, int accountNumber, int amount,
                 int = 0) const override {
        return banking.withdraw(accountNumber, amount);
    }
};

class TransferOperation final : public AccountOperation {
public:
    bool perform(bank& banking, int accountNumber, int amount,
                 int receiverAccountNumber) const override {
        return banking.transfer(accountNumber, receiverAccountNumber, amount);
    }
};

inline std::unique_ptr<AccountOperation> makeAccountOperation(int menuChoice) {
    switch (menuChoice) {
        case 1: return std::make_unique<DepositOperation>();
        case 2: return std::make_unique<WithdrawalOperation>();
        case 3: return std::make_unique<TransferOperation>();
        default: return nullptr;
    }
}
