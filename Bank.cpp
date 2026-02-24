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

    vector<BankAccount*> accounts;
    int choices;
    int flag = 1;

    while(flag){
        cout << "|| Creating Bank Account ||" << endl;
        cout << "1. Create Account" << endl;
        cout << "2. Deposit" << endl;
        cout << "3. WithDraw" << endl;
        cout << "4. Check Balance" << endl;
        cout << "5. Exit" << endl;
        cout << "Please enter service you need !!" <<endl;
        cin >> choices;

        switch(choices){
            case 1:{
               string name;
               int age , type;
               double balance;
               
               cout << "Enter the name : "<<endl;
               cin >> name;
               cout << "Enter the age : " << endl;
               cin >> age;
               cout << "Enter the initial balance : " << endl;
               cin >> balance;
               cout << "Enter the type of the account" << endl << "1. Savings Account (or) 2. Current Account" << endl;
               cin >> type;

               if(type == 1){
                     double rate;
                     cout << "Enter the interese rate : " << endl;
                     cin >> rate;

                     accounts.push_back(new SavingsAccount(name , age , balance , rate));
               }
               else{
                     int overdraft;
                     cout << "Enter the overdraft amount : " << endl;
                     cin >> overdraft;

                     accounts.push_back(new CurrentAccount(name , age , balance , overdraft));
               }
               cout << "Account created successfully" <<endl;
               cout << "Your account number : " << accounts.back()->getAccountNumber() << endl;
               break;
            }
            case 2:{
               int num;
               double amount;
               cout << "Kindly enter your Account number : ";
               cin >> num;
               
               int i = 0;
               for(i = 0 ; i < accounts.size() ; i++){
                   if(accounts[i]->getAccountNumber() == num){
                     cout << "Currently enter the amount to debit : ";
                     cin >> amount;
                     accounts[i]->deposit(amount);
                     cout << "Your new Balance after deposit is : " << accounts[i]->getbalance();
                     break;
                   }
               }
               if(i == accounts.size()) cout << "Enter the correct number . The number provided is not exist !!";
               break;
            }
            case 3:{
               int num;
               double amount;
               cout << "Kindly enter your Account number : ";
               cin >> num;
               
               int i = 0;
               for(i = 0 ; i < accounts.size() ; i++){
                   if(accounts[i]->getAccountNumber() == num){
                     cout << "Currently enter the amount to withdraw : ";
                     cin >> amount;
                     accounts[i]->withdrawal(amount);
                     cout << "Your new Balance after withdrawal is : " << accounts[i]->getbalance();
                     break;
                   }
               }
               if(i == accounts.size()) cout << "Enter the correct number . The number provided is not exist !!";
               break;
            }
            case 4:{
               int num;
               cout << "Kindly enter your Account number : ";
               cin >> num;
               
               int i = 0;
               for(i = 0 ; i < accounts.size() ; i++){
                   if(accounts[i]->getAccountNumber() == num){
                     cout << "Your acccount balance is : " << accounts[i]->getbalance() << endl;
                     break;
                   }
               }
               if(i == accounts.size()) cout << "Enter the correct number . The number provided is not exist !!";
               break;
            }
            case 5:
               cout << "GoodBye/---" << endl;
               flag = 0;
               break;
        }

    }   
}