#include<bits/stdc++.h>
using namespace std;

class BankAccount{
private:
    static int nextAccountNumber;
    int account_number;
    string name;
    int age;
    double account_balance;

public:
    BankAccount(string name , int age , double balance){
        this->name = name;
        this->age = age;
        account_balance = balance;
        account_number = nextAccountNumber++;
    }

    void deposit(double amount){
        account_balance += amount;
    }

    virtual void withdrawal(double amount){
        if(account_balance >= amount){
            account_balance -= amount;
            cout << "Thanks for the withdrawal" << endl;
            cout << "Current Balance : " << account_balance << endl;
        }
        else{
            cout << "Your current Savings : " << account_balance << endl;
            cout << "You doesn't have enough savings to withdrawal";
        }
    }

    string getname(){
        return name;
    }

    int getage(){
        return age;
    }

    double getbalance(){
        return account_balance;
    }

    int getAccountNumber(){
        return account_number;
    }
};

int BankAccount::nextAccountNumber = 1001;

class SavingsAccount : public BankAccount{
private:
     double interestRate;

public:
     SavingsAccount(string name , int age , double balance ,double rate) : BankAccount(name , age , balance){
        interestRate = rate;
     }

     void applyInterest(){
        double interest = getbalance() * interestRate/100;
        deposit(interest);

        cout << "NewBalance after Interest : " << getbalance() << endl;
     }
};

class CurrentAccount : public BankAccount{
private:
     int overDraft;

public:
     CurrentAccount(string name , int age , double balance , int amount) : BankAccount(name , age , balance){
          overDraft = amount;
     }

     void withdrawal(double amount){
         if(amount <= getbalance()+overDraft){
            deposit(-amount);
            cout << "Current Balance : " << getbalance() << endl;
         }
         else{
            cout << "Exceeds overdraft limit of" << overDraft << endl;
         }
     }
};

int main(){
   
    BankAccount* bob = new CurrentAccount("Bob" , 28 , 500.00 , 1000);
    BankAccount* alice = new CurrentAccount("Alice" , 29 , 5000.00 , 1000);
    BankAccount* dinesh = new CurrentAccount("Dinesh" , 28 , 1000.00 , 100);

    cout << bob->getAccountNumber() << endl;
    cout << alice->getAccountNumber() << endl;
    cout << dinesh->getAccountNumber() << endl;
}