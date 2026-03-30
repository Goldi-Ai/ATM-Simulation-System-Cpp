#include<iostream>
#include<fstream>
#include<string>
using namespace std;

string card;
int pin;
double balance;
int lang;

// language message
string msg(string en,string hi,string od){

if(lang==1) return en;
if(lang==2) return hi;
if(lang==3) return od;

return en;
}

void language(){

cout<<"Select Language\n";
cout<<"1 English\n";
cout<<"2 Hindi\n";
cout<<"3 Odia\n";
cout<<"Enter Choice: ";
cin>>lang;

}

// load account
bool loadAccount(){

ifstream f("accounts.txt");

string c;
int p;
double b;

while(f>>c>>p>>b){

if(c==card){

pin=p;
balance=b;
f.close();
return true;

}

}

f.close();
return false;
}

// save account
void saveAccount(){

ifstream f("accounts.txt");
ofstream t("temp.txt");

string c;
int p;
double b;

while(f>>c>>p>>b){

if(c==card)
t<<card<<" "<<pin<<" "<<balance<<endl;

else
t<<c<<" "<<p<<" "<<b<<endl;

}

f.close();
t.close();

remove("accounts.txt");
rename("temp.txt","accounts.txt");

}

// receipt
void receipt(string type,double amt){

cout<<"\n------CGU BANK RECEIPT------\n";

cout<<"Card: "<<card<<endl;

cout<<"Type: "<<type<<endl;

cout<<"Amount: "<<amt<<endl;

cout<<"Balance: "<<balance<<endl;

cout<<"----------------------------\n";

}

// transaction history
void transaction(string type,double amt){

ofstream f("trans.txt",ios::app);

f<<card<<" "<<type<<" "<<amt<<" "<<balance<<endl;

f.close();

}

// deposit
void deposit(){

double amt;

cout<<msg("Enter Amount: ","Amount dalo: ","Tanka dia: ");
cin>>amt;

balance+=amt;

saveAccount();
transaction("Deposit",amt);
receipt("Deposit",amt);

}

// withdraw
void withdraw(){

double amt;

cout<<msg("Enter Amount: ","Amount dalo: ","Tanka dia: ");
cin>>amt;

if(amt>balance)

cout<<msg("Insufficient Balance\n",
"Balance kam hai\n",
"Balance kam achhi\n");

else{

balance-=amt;

saveAccount();
transaction("Withdraw",amt);
receipt("Withdraw",amt);

}

}

// balance check
void balanceCheck(){

cout<<msg("Balance: ","Balance dekho: ","Balance dekha: ")
<<balance<<endl;

}

// change pin
void changePIN(){

int old;

cout<<msg("Enter Old PIN: ",
"Purana PIN dalo: ",
"Puruna PIN dia: ");

cin>>old;

if(old==pin){

cout<<msg("Enter New PIN: ",
"Naya PIN dalo: ",
"Nua PIN dia: ");

cin>>pin;

saveAccount();

cout<<msg("PIN Changed\n",
"PIN badal gaya\n",
"PIN badalila\n");

}

else

cout<<msg("Wrong PIN\n",
"Galat PIN\n",
"Bhula PIN\n");

}

// mini statement
void statement(){

ifstream f("trans.txt");

string c,type;
double amt,bal;

cout<<"\nMini Statement\n";

while(f>>c>>type>>amt>>bal){

if(c==card)

cout<<type<<" "<<amt<<" Balance:"<<bal<<endl;

}

f.close();

}

// ATM menu
void menu(){

int ch;

do{

cout<<"\n===== CGU BANK ATM =====\n";

cout<<"1 "<<msg("Balance","Balance dekho","Balance dekha")<<endl;
cout<<"2 "<<msg("Deposit","Paise jama","Tanka jama")<<endl;
cout<<"3 "<<msg("Withdraw","Paise nikalo","Tanka uthao")<<endl;
cout<<"4 "<<msg("Change PIN","PIN badlo","PIN badla")<<endl;
cout<<"5 "<<msg("Mini Statement","Mini statement dekho","Mini statement dekha")<<endl;
cout<<"6 "<<msg("Exit","Bahar jao","Bahara jao")<<endl;

cout<<msg("Enter Your Choice: ",
"Apna choice dalo: ",
"Choice dia: ");

cin>>ch;

switch(ch){

case 1: balanceCheck(); break;
case 2: deposit(); break;
case 3: withdraw(); break;
case 4: changePIN(); break;
case 5: statement(); break;
case 6: cout<<"Thank You\n"; break;

default: cout<<"Invalid Choice\n";

}

}while(ch!=6);

}

// admin
void admin(){

string ac;
int p;
double b;

cout<<"New Card Number: ";
cin>>ac;

cout<<"PIN: ";
cin>>p;

cout<<"Initial Balance: ";
cin>>b;

ofstream f("accounts.txt",ios::app);

if(!f){

cout<<"File Error\n";
return;

}

f<<ac<<" "<<p<<" "<<b<<endl;

f.close();

cout<<"Account Created Successfully\n";

}

// main
int main(){

cout<<"=============================\n";
cout<<"      CGU BANK ATM SYSTEM\n";
cout<<"=============================\n";

while(true){

int option;

cout<<"\n1 ATM\n";
cout<<"2 Admin Panel\n";
cout<<"3 Exit\n";

cout<<"Enter Your Choice: ";
cin>>option;

if(option==3){

cout<<"System Closed\n";
break;

}

if(option==2){

string pass;

cout<<"Admin Password: ";
cin>>pass;

if(pass=="admin123")

admin();

else

cout<<"Wrong Password\n";

}

if(option==1){

language();

cout<<msg("Enter Card Number: ",
"Card number dalo: ",
"Card number dia: ");

cin>>card;

if(loadAccount()){

int p,tries=0;

while(tries<3){

cout<<msg("Enter PIN: ",
"PIN dalo: ",
"PIN dia: ");

cin>>p;

if(p==pin){

menu();
break;

}

else{

cout<<msg("Wrong PIN\n",
"Galat PIN\n",
"Bhula PIN\n");

tries++;

}

}

if(tries==3)

cout<<msg("Card Blocked\n",
"Card block ho gaya\n",
"Card block hela\n");

}

else

cout<<msg("Card Not Found\n",
"Card nahi mila\n",
"Card milila nahi\n");

}

}

return 0;

}
