#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Transaction{
    private:
    double amount;
    string type; // bao gồm "deposit" và "withdrawal"
    string date;
    public:
    Transaction() : amount(0), type("none"), date("16/09/2025"){}
    Transaction(double _amount, string _type, string _date) : amount(_amount), type(_type), date(_date){}
    
    void display() const {
        cout << type << ": " << amount << " on " << date << endl;
    }

    friend istream& operator>>(istream& is, Transaction& t){
        cout << "Enter amount: ";
        is >> t.amount;
        cout << "Enter type (deposit/withdrawal): ";
        is >> t.type;
        cout << "Enter date: ";
        is >> t.date;
        return is;
    }

    double getAmount() const {
        return amount;
    }
    
    string getType() const {
        return type;
    }
};

class Account{
    protected: //protected để các lớp con có thể truyy cập
    string accountNumber;
    double balance;
    string ownerName;
    vector<Transaction> transactionHistory; //list lịch sử giao dịch
    public:
    Account() : accountNumber(""), balance(0), ownerName(""){}
    Account(string _accountNumber, string _ownerName, double _balance) : accountNumber(_accountNumber), ownerName(_ownerName), balance(_balance){}
    
    ~Account(){} // Destructor 

    void deposit(double amount){
        if (amount > 0){
            balance += amount;
            transactionHistory.push_back(Transaction(amount, "deposit", "16/09/2025"));
            cout << "Deposited " << amount << " to " << accountNumber << endl;
        } else{
            cout << "Invalid amount!" << endl;
        }
    }

    bool withdraw(double amount){
        if (amount > 0 && amount <= balance){
            balance -= amount;
            transactionHistory.push_back(Transaction(amount, "withdrawal", "16/09/2025"));
            cout << "Withdrawn " << amount << " from " << accountNumber << endl;
            return true;
        } else{
            cout << "Insufficient balance!" << endl;
            return false;
        }
    }

    void display() const{
        cout << "Account Number: " << accountNumber << endl;
        cout << "Owner: " << ownerName << endl;
        cout << "Balance: " << balance << endl;
        cout << "History:" << endl;
        for (const auto& t : transactionHistory){ //tham chiếu biến t dến từng thành phần trong list transactionHistory, consst để giữ t ko bị thay đổi, auto& để tự đông suy ra kiểu dữ liệu của t
            t.display();
        }
    }

    Account operator+=(const Transaction& t){
        if (t.getType() == "deposit") {
            deposit(t.getAmount());
        } else if (t.getType() == "withdrawal") {
            withdraw(t.getAmount());
        }
        return *this; //trả về 1 bản sao
    }

    bool operator==(const Account& other) const{
        return balance == other.balance;
    }

    friend ostream& operator<<(ostream& os, const Account& acc){
        os << acc.accountNumber << ", Balance: " << acc.balance;
        return os;
    }

    double getBalance() const {
        return balance;
    }
};

class SavingsAccount : public Account{
    private:
    double interestRate;
    int withdrawalCount;
    static const int withdrawalLimit = 2;
    public:
    SavingsAccount() : Account(), interestRate(0), withdrawalCount(0){}
    SavingsAccount(string _accountNumber, string _ownerName, double _balance, double _interestRate) : Account(_accountNumber, _ownerName, _balance), interestRate(_interestRate), withdrawalCount(0){}

    bool withdraw(double amount){
        if (withdrawalCount >= withdrawalLimit){
            cout << "Withdrawal limit reached!" << endl;
            return false;
        }
        if (amount > 0 && amount <= getBalance()){
            Account::withdraw(amount);
            withdrawalCount++;
            return true;
        } else{
            cout << "Insufficient balance!" << endl;
            return false;
        }
    }

    void applyInterest(){
        double interest = getBalance() * interestRate / 100;
        deposit(interest);
        cout << "Applied interest: " << interest << endl;
    }

    void display() const{
        Account::display();
        cout << "Interest Rate: " << interestRate << "%" << endl;
    }

    double getBalance() const{
        return Account::balance;
    }
};

class Customer{
    private:
    string name;
    string id;
    vector<Account> regularAccounts;
    vector<SavingsAccount> savingsAccounts;
    public:
    Customer() : name(""), id(""){}
    Customer(string _name, string _id) : name(_name), id(_id){}

    void createRegularAccount(string accountNumber, double initialBalance){
        regularAccounts.push_back(Account(accountNumber, name, initialBalance));
        cout << "Created regular account no. " << accountNumber << " successfully!" << endl;
    }

    void createSavingsAccount(string accountNumber, double initialBalance, double interestRate){
        savingsAccounts.push_back(SavingsAccount(accountNumber, name, initialBalance, interestRate));
        cout << "Created savings account no. " << accountNumber << " successfully!" << endl;
    }

    void displayInfo(){
        cout << "Customer: " << name << ", ID: " << id << endl;
        double totalBalance = 0;
        cout << "Regular Accounts:" << endl;
        for (const auto& acc : regularAccounts){
            acc.display();
            totalBalance += acc.getBalance();
        }
        cout << "Savings Accounts:" << endl;
        for (const auto& acc : savingsAccounts){
            acc.display();
            totalBalance += acc.getBalance();
        }
        cout << "Total Balance: " << totalBalance << endl;
    }
};

int main() {
    Customer customer("Mai Dang Quang", "19110054"); // tạo khách hàng

    customer.createRegularAccount("ACC001", 1000); // tạo tài khaoangr
    customer.createSavingsAccount("SAV001", 2000, 5);

    Account acc("ACC001", "Mai Dang Quang", 1000); // giao dịch trên tk thường
    Transaction t1(500, "deposit", "16/09/2025");
    acc += t1;
    Transaction t2(200, "withdrawal", "16/09/2025");
    acc += t2;
    cout << "Account Info: " << acc << endl;

    SavingsAccount sav("SAV001", "Mai Dang Quang", 2000, 5); //giao dịch trên tk tiết kiệm
    sav += Transaction(1000, "deposit", "16/09/2025");
    sav.withdraw(500); // Rút lần 1
    sav.withdraw(500); // Rút lần 2
    sav.withdraw(500); // Vượt giới hạn
    sav.applyInterest();
    sav.display();

    Account acc2("ACC002", "Nguyen Van A", 1300); //tạo tk thứ 2 để so sánh
    cout << "Accounts equal? " << (acc == acc2) << endl;

    customer.displayInfo();

    system("pause"); // tạm dừng chương trình tránh cmd bị tắt
    
    return 0;
}