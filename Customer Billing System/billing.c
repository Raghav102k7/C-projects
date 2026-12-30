#include <stdio.h>
#include <windows.h>
#include<time.h>
#include<stdlib.h>
#include<string.h>

#define GOTOXY(x, y) printf("\033[%d;%dH", (y), (x))

void delay(int seconds) {
    Sleep(seconds * 1000);
}
void input();
void writefile();
void search();
void output();

struct date {
int month;
int day;
int year;
};

struct account {
int number;
char name[100];
int acct_no ; 
char mobile_no[20];
char street[100];
char city[100];
char acct_type ; 
float oldbalance;
float newbalance;
float payment ; 
struct date lastpayment;
}customer;

int tl , sl , ts; 

int main(void) 
{
int i , n;
char ch;
for (;;) {
system("cls");
printf(" CUSTOMER BILLNG SYSTEM : \n \n");
printf("============================== \n \n");
printf(" 1 : ADD account on list \n");
printf("2: SEARCH  customer account  \n");
printf("3 : EXIT \n");
printf("============================= \n");


do 
{
printf("\n Select what u want to do ??  \n");
scanf(" %c", &ch);
}while (ch<='0' || ch>'3');

switch(ch)
{
case '1' :
system ("cls");
printf(" \n  How many customer accounts : ");
scanf("%d", &n);
getchar();

for(i=0 ; i<n ; i++){
   input();
    if (customer.payment > 0.0)
 customer.acct_type = (customer.payment < customer.oldbalance) ? '0' : 'C';
    else 
    customer.acct_type=(customer.oldbalance > 0) ? 'D': 'C' ;
    customer.newbalance = customer.oldbalance - customer.payment ;
    writefile();
}
break;

case '2':
getchar();
system("cls");
printf("Search by what ?? \n\n");
printf("1: -------- Search by customer number \n");
printf("2:----------Search by customer name \n");
search();
break;


case '3' : 
system("cls");
Sleep(500);
GOTOXY(10,25);
printf("A project by Raghav");
Sleep(1500);
exit(0);
}
}
return 0;
}

void input()
{
FILE *fp= fopen("file.txt", "ab+");
fseek(fp , 0 , SEEK_END);
tl = ftell(fp);
sl = sizeof(customer);
ts = tl/sl;
if (ts > 0) {
    fseek(fp, (ts - 1) * sl, SEEK_SET);
    fread(&customer, sizeof(customer), 1, fp);
} else {
    customer.number = 0;
}
printf("\nCustomer no : %d\n", ++customer.number);
fclose(fp);

printf("Account number : ");
scanf("%d", &customer.acct_no);
getchar();
printf("\n   Name : ");
scanf("%s", customer.name);
getchar();
printf("\n mobile no : ");
scanf("%19s", customer.mobile_no);
getchar();
printf("\n   street :  ");
scanf("%s", customer.street);
getchar();
printf("\n   city : ");
scanf("%s", customer.city);
getchar();
printf("\n    previous balance : ");
scanf("%f", &customer.oldbalance);
getchar();
printf("\n Current Payment : ");
scanf("%f", &customer.payment);
getchar();
printf(" Payment date (mm/dd/yyyy) : ");
scanf("%d/%d/%d", &customer.lastpayment.month, &customer.lastpayment.day , &customer.lastpayment.year);
getchar();
}

void writefile()
{
    FILE *fp;
    fp = fopen("file.txt", "ab+");
    fwrite(&customer,sizeof(customer), 1 , fp);
    fclose(fp);
    return;
}

void search()
{
char ch;
char nam[100];
int n,i,m=1;
FILE *fp;
fp=fopen("file.txt","rb");

do
{
printf("\n enter your choice : ");
ch = getchar();
}while(ch!='1' && ch!='2');

switch(ch)
{
case'1':
fseek(fp,0,SEEK_END);
tl = ftell(fp);
sl= sizeof(customer);
ts = tl/sl;
do
{
    printf("\n  choose customer number : ");
    scanf("%d", &n);
if (n<=0 || n>ts)
printf("\n enter correct \n");
else {
    fseek(fp,(n-1)*sl, SEEK_SET);
    fread(&customer,sl,1,fp);
    output();
}
printf("\n\n again? (y/n)");
scanf(" %c", &ch);
}while(ch=='y');
fclose(fp);
break;

case '2': 
fseek(fp,0,SEEK_END);
tl=ftell(fp);
sl=sizeof(customer);
ts=tl/sl;
do
{
    printf("\n enter the name : ");
scanf("%s", nam);
fseek(fp,0,SEEK_SET);
m=1;
for(i=0 ; i<ts ; i++)
{
    fread(&customer,sizeof(customer),1,fp);
if(strcmp(customer.name,nam)==0)
{
    output();
    m=0;
    break;
}
}
if(m!=0)
printf("\n\n doesn't exist \n");
printf("\n another ?? (y/n) ");
scanf(" %c", &ch);
}while(ch=='y');
fclose(fp);
return;
}
}
void output()
{
printf("\n\n Customer no : %d \n", customer.number);
printf("Name : %s \n", customer.name);
printf("Mobile no : %s \n", customer.mobile_no);
printf("Account number : %d \n", customer.acct_no);
printf(" Street : %s \n", customer.street);
printf("  City : %s \n", customer.city);
printf("Old balance : %.2f \n", customer.oldbalance);
printf("  Current Payment : %.2f \n", customer.payment);
printf(" New balance : %.2f \n", customer.newbalance);
printf("Payment date : %d/%d/%d \n\n", customer.lastpayment.month, customer.lastpayment.day,customer.lastpayment.year);
printf("   Account status : ");

switch(customer.acct_type)
{
    case 'C' :
    printf("CURRENT \n\n");
    break;
    case '0':
    printf("OVERDUE \n\n");
    break;
    case 'D':
    printf("DELINQUENT \n\n");
    break;
    default:
    printf("ERROR \n\n");
}
return;
}