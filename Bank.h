#ifndef BankSystem_H
#define BankSystem_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <windows.h>
#define MAX_Tran 250

// Structures
typedef struct {
    int month;
    int year;
} dateOpened;

typedef struct {
    char accNumber[50];
    char name[50];
    char email[50];
    double balance;
    dateOpened date;
    char mobile[50];
    char status[20];
} info;


// Function prototypes
void addAccount();
void Delete();
void modifyAccount();
void changeStatus();
void login();
void menu();
void quit();
int withdraw();
int deposit();
int transfer();
void Report();
void PRINT();
void advancedSearch();
int Search(int flag, char acc_Number[50]);
info LOAD(int targetIndex);
int Save(info* racc, float d, info* sacc, float w);
int dailyLimit(const char* accNumber, float t);
void deletemultiple();

// Auxiliary Functions
int onlyDigit(const char *s);
int checkLength(const char *s, int length);
int checkEmail(const char *s);
int validateBalance(const char *s);
void trim(char *s);
void strtolower(char *s);
void printDate(info acc);
void gettoday(int *day,int *month,int *year);
info* sortByName(int count);
info* sortByBalance(int count);
info* sortByDateOpened(int count);
info* sortByStatus(int count);
#endif
