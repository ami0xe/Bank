#include <iostream>
#include <string>

class BankAccount
{
 public:
 BankAccount(std::string newOwner,int newBalance){owner=newOwner;balance=newBalance;}

//Додати метод нарахування відсотків.
void applyInterest(int v)
{
    if (v > 0)
      {
          int interestAmount = (balance * v) / 100;

          if (interestAmount > 0) 
          {
              balance += interestAmount;
              std::cout << "Нараховано відсотки: " << interestAmount << ". Новий баланс: " << balance << std::endl;
          } else {
              std::cout << "Сума відсотків занадто мала для нарахування." << std::endl;
          }
      }
}

 void deposit(int newBalance)
 {
     balance += newBalance;
     std::cout<<"Ваше внесення: "<<newBalance<<". Оновлений баланс: "<<balance<<std::endl;
 }

 void withdraw(int newBalance)
 {
     if (newBalance>0 && newBalance<=balance)
     {
      balance-=newBalance;
      std::cout<<"Сума зняття: "<<newBalance<<". Оновлений баланс: "<<balance<<std::endl;
     }
     else
     {
         std::cout<<"Недостатньо коштів або ввели не правильне число. Баланс:"<<balance<<std::endl;
     }
 }

 int getBalance()
 {
     return balance;
 }

 std::string getOwner()
 {
     return owner;
 }
    

 private:
 std::string owner;
 int balance;
};

class Bank
{
 public:
     Bank()
     {
      numAccounts=0;
     }

 void createAccount(std::string owner, int newBalance = 0)
 {
  BankAccount* newAccount = new BankAccount(owner, newBalance);
  accounts[numAccounts] = newAccount;
  numAccounts++;
  std::cout << "Рахунок для " << owner << " створений."<< std::endl;
 }

 BankAccount* getAccount(std::string owner)
 {
     for (int i = 0; i < numAccounts; ++i) {
            
            if (accounts[i] != nullptr && accounts[i]->getOwner() == owner) {
                return accounts[i];
            }   
     }
     return nullptr;
 }
 

 private:
 static const int MAX_ACCOUNTS = 100;
 BankAccount* accounts[MAX_ACCOUNTS];
 int numAccounts;
};

int main()
{
 Bank myBank;

 do
 {
  int v;
  std::cout << "--- Банк ---\n" 
  <<"ОпціЇ: \n"
  <<"1: Створення рахунку.\n"
  <<"2: Наявність рахунку.\n"
  <<"3: Показати баланс рахунку.\n"
  <<"4: Внести кошти.\n"
  <<"5: Зняти кошти.\n"
  <<"6: Нарахувати відсотки.\n"
  <<"0: Вихід-\n";
  std::cin>>v;

  switch (v)
  {
   case 1:
   {
   std::string ownerName;
    int startBalance = 0;

   std::cout << "  [1. Створення рахунку]\n";
   std::cout << "  Введіть ім'я власника: ";
   std::cin>> ownerName;
   std::cout << "  Введіть початковий баланс: ";
   std::cin >> startBalance;

   myBank.createAccount(ownerName, startBalance);
   break;
   }
   case 2:
   {
   std::string ownerName;
   std::cout << "  [2. Перевірка рахунку]\n";
   std::cout << "  Введіть ім'я власника: ";
   std::cin>>ownerName;

   BankAccount* acc = myBank.getAccount(ownerName);
   if (acc != nullptr) 
   {
     std::cout << "  -> Рахунок для '" << ownerName << "' знайдено.\n";
   } else {
       std::cout << "  -> Рахунок для '" << ownerName << "' НЕ знайдено.\n";
   }
      break;
   }
   case 3:
   {
   std::string ownerName;
   std::cout << "  [3. Перевірка балансу]\n";
   std::cout << "  Введіть ім'я власника: ";
   std::cin>>ownerName;

   BankAccount* acc = myBank.getAccount(ownerName);
   if (acc != nullptr)
   {
      std::cout << "  -> Баланс для '" << ownerName << "': " << acc->getBalance() << "\n";
   } else {
        std::cout << "  -> Рахунок для '" << ownerName << "' НЕ знайдено.\n";
     }
   break;
   }
   case 4:
   {
    std::string ownerName;
    int amount;
    std::cout << "  [4. Депозит]\n";
    std::cout << "  Введіть ім'я власника: ";
    std::cin>>ownerName;

    BankAccount* acc = myBank.getAccount(ownerName);
     if (acc != nullptr) {
       std::cout << "  Введіть суму для внесення: ";
       std::cin >> amount;
          acc->deposit(amount);
     } else {
         std::cout << "  -> Рахунок для '" << ownerName << "' НЕ знайдено.\n";
     }
     break;
   }
   case 5:
   {
    std::string ownerName;
    int amount;
     std::cout << "  [5. Зняття коштів]\n";
    std::cout << "  Введіть ім'я власника: ";
    std::cin>>ownerName;

    BankAccount* acc = myBank.getAccount(ownerName);
    if (acc != nullptr) {
      std::cout << "  Поточний баланс: " << acc->getBalance() << "\n";
      std::cout << "  Введіть суму для зняття: ";
      std::cin >> amount;

        acc->withdraw(amount);
    } else {
       std::cout << "  -> Рахунок для '" << ownerName << "' НЕ знайдено.\n";
    }
    break;
   }
  case 6:
  {
    std::string ownerName;
    int v;
    std::cout << "  [5. Зняття коштів]\n";
    std::cout << "  Введіть ім'я власника: ";
    std::cin>>ownerName;

    BankAccount* acc = myBank.getAccount(ownerName);
    if (acc != nullptr) {
      std::cout << "  Поточний баланс: " << acc->getBalance() << "\n";
      std::cout << "  Введіть відсоток для нарахування: ";
      std::cin >> v;

        acc->applyInterest(v);
    } else {
       std::cout << "  -> Рахунок для '" << ownerName << "' НЕ знайдено.\n";
    }

    break;
  }

   default:
   return 0;
  }
 } while(1);
}
