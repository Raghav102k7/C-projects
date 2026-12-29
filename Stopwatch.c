/*
This is a C program to design a digital stopwatch 
This is my first ever project in C.
I'll begin the project now.
*/ 
#include<stdio.h>
#include<time.h>
#include<stdlib.h>
#include<windows.h>

int main(){
int hour , second , minute ; 

hour = second = minute = 0;

for(; ;){
    system("cls");
    printf("%02d : %02d : %02d" , hour , minute , second );
fflush(stdout);
second++;
if(second == 60){
    minute++;
    second=0;
}
if (minute == 60){
hour++;
minute =0;
second=0;
}
if ( hour == 24){
    hour=0;
    minute=0;
    second=0;
}
Sleep(1000);

}

 return 0;
}