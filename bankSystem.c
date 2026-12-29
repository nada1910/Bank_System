#include "BANK.h"

// Global variables
FILE *fptr;
FILE *user;
FILE *modify;
FILE *ptr2;
FILE *status;
FILE *ptr;
info acc;

void gettoday(int *day,int *month,int *year)
{
    time_t now=time(NULL);
    struct tm *t=localtime(&now);
    *day =t->tm_mday;
    *month = t->tm_mon +1;
    *year =t->tm_year+1900;
}

void login()
{
    char un[30], ps[30], arr[50], *took, input[10];
    int x = 0, y = 0, redo;
    FILE *f = fopen("users.txt", "r");
    if (!f)
    {
        printf("Error opening users file.\n");
        exit(1);
    }

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 3);
    printf("\t\t\t\t\t Welcome To LOGIN Page \t\t\t\t\t\n");
    printf("Please Enter The UserName: ");
    SetConsoleTextAttribute(hConsole, 7);
    fgets(un, sizeof(un), stdin);
    un[strcspn(un, "\n")] = 0;

    while (fgets(arr, sizeof(arr), f))
    {
        took = strtok(arr, " ");
        x = strcmp(took, un);
        took = strtok(NULL, "\n");

        if (x == 0)
            break;
    }

    if (x == 0)
    {
        SetConsoleTextAttribute(hConsole, 3);
        printf("Please Enter The Password: ");
        SetConsoleTextAttribute(hConsole, 7);
        fgets(ps, sizeof(ps), stdin);
        ps[strcspn(ps, "\n")] = 0;

        y = strcmp(took, ps);
        if (y == 0)
        {
            SetConsoleTextAttribute(hConsole, 2);
            printf("LOGIN DONE SUCCESSFULLY WELCOME!\n");
            SetConsoleTextAttribute(hConsole, 7);
            fclose(f);
            return;
        }
        else
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Ooops.. WRONG PASSWORD\n");
        }
    }
    else
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Ooops.. WRONG USERNAME\n");
    }


    SetConsoleTextAttribute(hConsole, 3);
    printf("Enter 1 if you want to try again otherwise exit: ");
    SetConsoleTextAttribute(hConsole, 7);

    if (fgets(input, sizeof(input), stdin) != NULL)
    {
        if (sscanf(input, "%d", &redo) == 1)
        {
            if (redo == 1)
            {
                fclose(f);
                login();
                return;
            }
            else if (redo == 0)
            {
                fclose(f);
                quit();
                return;
            }
        }
    }


    SetConsoleTextAttribute(hConsole, 12);
    printf("Invalid input.\n");
    SetConsoleTextAttribute(hConsole, 7);
    fclose(f);
    quit();
}

void quit(void)
{
    HANDLE hConsole=GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 12);
    printf("Exit the program......");
    SetConsoleTextAttribute(hConsole, 7);
    exit(0);
}

void menu()
{
    int x,y;
    HANDLE hConsole=GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 15);
    printf("ADD\t\t\tDELETE\t\t\tMODIFY\t\t\tSEARCH\t\t\tADVANCEDSEARCH\n\n0\t\t\t1\t\t\t2\t\t\t3\t\t\t4\t\t\t\n\nCHANGE-STATUS\t\tWITHDRAW\t\tDEPOSIT\t\t\tTRANSFERE\t\tREPORT\t\t\t\n\n5\t\t\t6\t\t\t7\t\t\t8\t\t\t9\t\t\t\n\nPRINT\t\t\tDelete Multiple\t\tQUIT\t\t\n\n10\t\t\t11\t\t\t12\n");
    SetConsoleTextAttribute(hConsole, 7);
    while(1)
    {
        printf("Please select one of these options: ");
        if(scanf("%d",&x)!=1)
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Invalid Input!\n");
            SetConsoleTextAttribute(hConsole, 7);
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
        else break;
    }
    getchar();
    switch(x)
    {
    case 0 :
        addAccount();
        break;
    case 1 :
        Delete();
        break;
    case 2 :
        modifyAccount();
        break;
    case 3 :
        Search (1,"1");
        break;
    case 4 :
        advancedSearch();
        break;
    case 5 :
        changeStatus();
        break;
    case 6 :
        withdraw();
        break;
    case 7 :
        deposit();
        break;
    case 8 :
        transfer();
        break;
    case 9 :
        Report();
        break;
    case 10:
        PRINT();
        break;
    case 11:
        deletemultiple();
        break;
    case 12:
        quit();
    default :
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("GO BACK TO MENU (CLICK 1) \nOTHERWISE EXIT ");
        SetConsoleTextAttribute(hConsole, 7);
        scanf("%d",&y);
        if (y==1)menu();
        else quit();
    }
    }
}

int Save(info* racc,float d,info* sacc,float w)
{
    while(1){
    int c;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    char answer[10];
    FILE* fptr;
    SetConsoleTextAttribute(hConsole, 2);
    printf("Do you want to save (Y/N): ");
    SetConsoleTextAttribute(hConsole, 7);
    if (!fgets(answer, sizeof(answer), stdin))
        return 0;
    answer[strcspn(answer, "\n")] = '\0';
    char ch = tolower(answer[0]);


    if (ch=='y')
    {
        FILE *f = fopen("accounts.txt", "r");
        FILE *temp = fopen("temp.txt", "w");
        char line[256];
        if(!f||!temp)
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Error in opening the file");
            SetConsoleTextAttribute(hConsole, 7);
            return -1;
        }
       while(fgets(line, sizeof(line), f))
        {
            char accnum[50];
            sscanf(line, "%49[^,]", accnum);
            trim(accnum);

            if(racc&&strcmp(accnum, racc->accNumber) == 0)
            {

                fprintf(temp, "%s,%s,%s,%.2lf,%s,%02d-%d,%s\n",
                        racc->accNumber,
                        racc->name,
                        racc->email,
                        racc->balance+d,
                        racc->mobile,
                        racc->date.month,
                        racc->date.year,
                        racc->status
                       );

            }
            else if(sacc&&strcmp(accnum, sacc->accNumber) == 0)
            {
                fprintf(temp, "%s,%s,%s,%.2lf,%s,%02d-%d,%s\n",
                        sacc->accNumber,
                        sacc->name,
                        sacc->email,
                        sacc->balance-w,
                        sacc->mobile,
                        sacc->date.month,
                        sacc->date.year,
                        sacc->status
                       );
            }

            else
            {

                fputs(line, temp);
            }
        }

        fclose(f);
        fclose(temp);
        remove("accounts.txt");
        rename("temp.txt", "accounts.txt");



        return 1;
    }
   else if (ch=='n')
    {
        return 0;
    }
   else{
    SetConsoleTextAttribute(hConsole, 12);
    printf("Invalid input\n");
   printf("Please enter y/n \n");
    SetConsoleTextAttribute(hConsole, 7);
    continue;
   }


}
}

void advancedSearch()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    char s[100], str[300], lowerName[100];
    char *token;
    int index = 0;
    int flag = 1;

    SetConsoleTextAttribute(hConsole, 3);
    printf("Enter the name: ");
    SetConsoleTextAttribute(hConsole, 7);
    fgets(s, sizeof(s), stdin);
    int i,valid=1;
    for(i=0; s[i]!='\0'; i++)
        {
            if(!isalpha(s[i])&& s[i] != ' ')
            {
                valid=0;
                SetConsoleTextAttribute(hConsole, 12);
                printf("Invalid Input! Letters Only.\n");
                SetConsoleTextAttribute(hConsole, 7);
                return;
            }

        if (valid)
            break;

    }
    trim(s);
    strtolower(s);
    FILE *fr = fopen("accounts.txt", "r");
    if(!fr)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Error accessing file\n");
        SetConsoleTextAttribute(hConsole, 7);
        return;
    }

    while(fgets(str, sizeof(str), fr))
    {
        token = strtok(str, ",");   // skip acc number
        token = strtok(NULL, ",");   // get name

        if(token)
        {
            strcpy(lowerName, token);
            trim(lowerName);
            strtolower(lowerName);

            // check full match
            if(strstr(lowerName, s) != NULL)
            {
                info acc = LOAD(index);
                flag = 0;
                SetConsoleTextAttribute(hConsole, 3);
                printf("Account Information\n");
                SetConsoleTextAttribute(hConsole, 7);
                printf("Account Number: %s\n", acc.accNumber);
                printf("Name: %s\n", acc.name);
                printf("E-mail: %s\n", acc.email);
                printf("Balance: %.2f\n", acc.balance);
                printf("Mobile: %s\n", acc.mobile);
                printDate(acc);

                trim(acc.status);
                if(strcmp(acc.status, "active")==0)
                    SetConsoleTextAttribute(hConsole, 2);  // green
                else
                    SetConsoleTextAttribute(hConsole, 12); // red

                printf("Status: %s\n\n", acc.status);
                SetConsoleTextAttribute(hConsole, 7);
            }

        }

        index++;
    }
    if(flag)
    {
    SetConsoleTextAttribute(hConsole, 12);
    printf("No account was found");
    SetConsoleTextAttribute(hConsole, 7);
    }
    fclose(fr);
}

int Search(int flag,char acc_Number[50]) //if any function need to search only call by (0,acc_number)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    char s[250];
    char searchNum[50];
    char buffer[50];
    char *token;
    int index =0;
    int foundIndex = -1;
    strcpy(buffer,acc_Number);
    trim(buffer);
    if(strcmp(buffer,"1") == 0)

    {
        SetConsoleTextAttribute(hConsole, 3);
        printf("Enter the account number:");
        SetConsoleTextAttribute(hConsole, 7);
        fgets(buffer,50, stdin);
        trim(buffer);
    }
      if (!onlyDigit(buffer)&& flag == 1)
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Invalid Input! Digits Only.\n");
            SetConsoleTextAttribute(hConsole, 7);
            return -3;
        }
    FILE *fr=fopen("accounts.txt","r");

    if(fr == NULL && flag ==1)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Error in accessing info\nPlease restart Program");
        SetConsoleTextAttribute(hConsole, 7);
        return -2;
    }


    while(fgets(s,250,fr))
    {
        token = strtok(s,",");
        strcpy(searchNum,token);
        trim(searchNum);

        if (strcmp(buffer,searchNum) == 0)
        {
            foundIndex = index;
            break;
        }

        index++;
    }

    fclose(fr);

    if(foundIndex == -1 && flag == 1)
    {
        SetConsoleTextAttribute(hConsole, 12);  // red
        printf("Account not found\n");
        SetConsoleTextAttribute(hConsole, 7);   // default

        return -1;
    }

    if(flag)
    {
        info acc = LOAD(foundIndex);
        SetConsoleTextAttribute(hConsole, 3);
        printf("Account Information\n");
        SetConsoleTextAttribute(hConsole, 7);
        printf("Account Number : %s \n",acc.accNumber);
        printf("Name : %s\n",acc.name);
        printf("E-mail : %s\n",acc.email);
        printf("Balance : %.2f\n",acc.balance);
        printf("Mobile: %s\n",acc.mobile);
        printDate(acc);
        if(strcmp(acc.status,"active")==0)
        {
            SetConsoleTextAttribute(hConsole, 2);
            printf("Status: %s\n",acc.status);
            SetConsoleTextAttribute(hConsole, 7);

        }
        else
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Status: %s\n",acc.status);
            SetConsoleTextAttribute(hConsole, 7);

        }

    }

    return foundIndex;

}

info LOAD(int targetIndex)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    info acc;
    FILE *fr = fopen("accounts.txt", "a+");
    if (!fr)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("File error\n");
        SetConsoleTextAttribute(hConsole, 7);
        return acc;
    }

    char str[200];
    char *token;
    int index = 0;


    while (fgets(str, 200, fr))
    {
        if (index == targetIndex)
        {
            token = strtok(str, ",");
            strcpy(acc.accNumber, token);

            token = strtok(NULL, ",");
            strcpy(acc.name, token);

            token = strtok(NULL, ",");
            strcpy(acc.email, token);

            token = strtok(NULL, ",");
            acc.balance = atof(token);

            token = strtok(NULL, ",");
            strcpy(acc.mobile, token);

            token = strtok(NULL, "-");
            acc.date.month = atoi(token);

            token = strtok(NULL, ",");
            acc.date.year = atoi(token);

            token = strtok(NULL, ",");
            strcpy(acc.status, token);
            trim(acc.status);

            break;
        }
        index++;
    }

    fclose(fr);
    return acc;
}

int dailyLimit(const char* accNumber, float t)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    char filename[20],accCopy[20];
    FILE *fptr;
    int td,tm,ty;
    int d,m,y;
    float sumwds,amount;
    char type;
    char line[200];
    gettoday(&td,&tm,&ty);
    strcpy(accCopy,accNumber);
    accCopy[strcspn(accCopy, "\n")] = '\0';
    snprintf(filename, sizeof(filename), "%s.txt", accCopy);
    sumwds=0.0;
    fptr=fopen(filename,"r");
    if(!fptr)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("File error!\n");
        SetConsoleTextAttribute(hConsole, 7);
        return -1;
    }
    while(fgets(line,sizeof(line),fptr))
    {
        if(sscanf(line,"%c:%f %d/%d/%d",&type,&amount,&d,&m,&y)==5)
        {
            if(type=='W'&&d==td&&m==tm&&y==ty)
            {
                sumwds+=amount;
            }
        }
    }
    fclose(fptr);
    if (sumwds+t>50000)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("You exceed the daily limit of withdraws in one day!\n");
        SetConsoleTextAttribute(hConsole, 7);
        return -1;
    }
    else
    {

        return 1;
    }
}

int withdraw()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    float t;
    int c,day,month,year;
    int limit_check;
    char balanceString[50];
    char accno[50];
    char filename[200];
    info acc;
    FILE *fptr;
    SetConsoleTextAttribute(hConsole, 3);
    printf("Enter account number:");
    SetConsoleTextAttribute(hConsole, 7);
    fgets(accno,sizeof(accno),stdin);
    int search = Search(0,accno);
    acc=LOAD(search);
    accno[strcspn(accno, "\n")] = '\0';
    snprintf(filename, sizeof(filename), "%s.txt", accno);
    if (!onlyDigit(accno))
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Invalid Input! Digits Only.\n");
        SetConsoleTextAttribute(hConsole, 7);
    }
    else
    {
        if(search==-1)
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Please enter a valid account number \n");
            SetConsoleTextAttribute(hConsole, 7);
            return -1;
        }

        else
        {
            if(strcmp(acc.status,"inactive")==0)
            {
                SetConsoleTextAttribute(hConsole, 12);
                printf("The account is not active! \n");
                printf("Please enter a valid account number\n");
                SetConsoleTextAttribute(hConsole, 7);
                return -1;
            }

            else
            {
                SetConsoleTextAttribute(hConsole, 3);
                printf("Enter the amount of money you want to withdraw: ");
                SetConsoleTextAttribute(hConsole, 7);
                fgets(balanceString, sizeof(balanceString), stdin);
                balanceString[strcspn(balanceString, "\n")] = '\0';
                if (!validateBalance(balanceString))
                {
                    SetConsoleTextAttribute(hConsole, 12);
                    printf("Invalid Format.\n");
                    printf("Please enter a valid amount format");
                    SetConsoleTextAttribute(hConsole, 7);
                    return -1;
                }
                t = atof(balanceString);
                if(t>10000)
                {
                    SetConsoleTextAttribute(hConsole, 12);
                    printf("The maximum ammount to withdraw is 10,000$ per transaction \n");
                    printf("Please enter a valid amount \n");
                    SetConsoleTextAttribute(hConsole, 7);
                    return -1;
                }
                else if(acc.balance<t)
                {
                    SetConsoleTextAttribute(hConsole, 12);
                    printf("There is no enough balance to withdraw this ammount \n");
                    printf("Please enter a valid amount \n");
                    SetConsoleTextAttribute(hConsole, 7);
                    return -1;
                }
                else
                {
                    limit_check=dailyLimit(acc.accNumber,t);

                    if(limit_check==-1)
                    {
                        return -1;
                    }

                    else if(limit_check==1)
                    {
                        if(Save(NULL,0,&acc,t)==1)
                        {
                            acc.balance-=t;
                            gettoday(&day,&month,&year);
                            LOAD(Search(0,accno));
                            fptr=fopen(filename,"a");
                            if(!fptr)
                            {
                                SetConsoleTextAttribute(hConsole, 12);
                                printf("Error in opening the file\n");
                                SetConsoleTextAttribute(hConsole, 7);
                                return -1;
                            }
                            fprintf(fptr,"W:%.2f  %d/%d/%d  \n",t,day,month,year);
                            SetConsoleTextAttribute(hConsole, 2);
                            printf("The transaction is saved successfully \n");
                            SetConsoleTextAttribute(hConsole, 7);
                            fclose(fptr);
                        }

                        else
                        {
                            SetConsoleTextAttribute(hConsole, 12);
                            printf("The transaction is not saved \n");
                            SetConsoleTextAttribute(hConsole, 7);

                        }
                    }
                }
            }
        }
    }

}

int deposit()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    float t;
    char balanceString[50];
    char accno[50];
    char filename[50];
    info acc;

    SetConsoleTextAttribute(hConsole, 3);
    printf("Enter the account number: ");
    SetConsoleTextAttribute(hConsole, 7);
    fgets(accno, sizeof(accno), stdin);
    accno[strcspn(accno, "\n")] = '\0';
     if (!onlyDigit(accno))
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Invalid Input! Digits Only.\n");
        SetConsoleTextAttribute(hConsole, 7);
    }
    else{
    int search = Search(0, accno);
    if (search == -1)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Account not found\n");
        SetConsoleTextAttribute(hConsole, 7);
        return -1;
    }

    acc = LOAD(search);

    if (strcmp(acc.status, "inactive") == 0)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("The account is not active!\n");
        SetConsoleTextAttribute(hConsole, 7);
        return -1;
    }
    snprintf(filename, sizeof(filename), "%s.txt", accno);
    SetConsoleTextAttribute(hConsole, 3);
    printf("Enter the amount of money you want to deposit: ");
    SetConsoleTextAttribute(hConsole, 7);
    fgets(balanceString, sizeof(balanceString), stdin);
    balanceString[strcspn(balanceString, "\n")] = '\0';
    if (!validateBalance(balanceString))
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Invalid Balance Format.\n");
        SetConsoleTextAttribute(hConsole, 7);
        return -1;
    }

    t = atof(balanceString);

    if (t > 10000)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("The maximum amount to deposit is 10,000$ per transaction\n");
        SetConsoleTextAttribute(hConsole, 7);
        return -1;
    }
    if (Save(&acc, t, NULL, 0) == 1)
    {
        FILE *fptr;

        acc.balance += t;
        fptr = fopen(filename, "a");
        if (!fptr)
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Error in opening the file\n");
            SetConsoleTextAttribute(hConsole, 7);
            return -1;
        }

        fprintf(fptr, "D:%.2f\n", t);
        fclose(fptr);

        SetConsoleTextAttribute(hConsole, 2);
        printf("The transaction is saved successfully\n");
        SetConsoleTextAttribute(hConsole, 7);
        return 1;
    }
    else
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("The transaction is not saved\n");
        SetConsoleTextAttribute(hConsole, 7);
        return -1;
    }
   }
}

int transfer()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    float t;
    char saccno[50];
    char raccno[50];
    char balanceString[50];
    char sfilename[200];
    char rfilename[200];
    info sacc, racc;
    FILE *sptr, *rptr;
    SetConsoleTextAttribute(hConsole, 3);
    printf("Enter the sender account number: ");
    SetConsoleTextAttribute(hConsole, 7);
    fgets(saccno, sizeof(saccno), stdin);
    int search = Search(0, saccno);
    sacc = LOAD(search);
    saccno[strcspn(saccno, "\n")] = '\0';
    snprintf(sfilename, sizeof(sfilename), "%s.txt", saccno);
     if (!onlyDigit(saccno))
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Invalid Input! Digits Only.\n");
        SetConsoleTextAttribute(hConsole, 7);
        return -1;
    }
    if (search == -1)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Please enter a valid account number \n");
        SetConsoleTextAttribute(hConsole, 7);
        return -1;
    }
    else
    {
        if (strcmp(sacc.status, "inactive") == 0)
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("The sender account is not active! \n");
            SetConsoleTextAttribute(hConsole, 3);
            return 0;
        }
        else
        {
            SetConsoleTextAttribute(hConsole, 3);
            printf("Enter the amount of money you want to transfer: ");
            SetConsoleTextAttribute(hConsole, 7);
            fgets(balanceString, sizeof(balanceString), stdin);
            balanceString[strcspn(balanceString, "\n")] = '\0';
            if (!validateBalance(balanceString))
            {
                SetConsoleTextAttribute(hConsole, 12);
                printf("Invalid Balance Format.\n");
                SetConsoleTextAttribute(hConsole, 7);
                return -1;
            }
            t = atof(balanceString);
            if (sacc.balance < t)
            {
                SetConsoleTextAttribute(hConsole, 12);
                printf("There is no enough balance to transfer this ammount \n");
                SetConsoleTextAttribute(hConsole, 7);
                return 0;
            }
            else
            {
                SetConsoleTextAttribute(hConsole, 3);
                printf("Enter the reciver account number: ");
                SetConsoleTextAttribute(hConsole, 7);
                fgets(raccno, sizeof(raccno), stdin);
                int searchR = Search(0, raccno);
                racc = LOAD(searchR);
                raccno[strcspn(raccno, "\n")] = '\0';
                snprintf(rfilename, sizeof(rfilename), "%s.txt", raccno);
                 if (!onlyDigit(raccno))
                 {
                  SetConsoleTextAttribute(hConsole, 12);
                  printf("Invalid Input! Digits Only.\n");
                  SetConsoleTextAttribute(hConsole, 7);
                  }
                if(strcmp(saccno,raccno)==0)
                {
                    SetConsoleTextAttribute(hConsole, 12);
                    printf("Sender and reciver accounts cant be the same \n");
                    printf("Enter a valid reciver account \n");
                    SetConsoleTextAttribute(hConsole, 7);
                    return -1;
                }
                else
                {
                    if (searchR == -1)
                    {
                        SetConsoleTextAttribute(hConsole, 12);
                        printf("Please enter a valid account number \n");
                        SetConsoleTextAttribute(hConsole, 7);
                        return -1;
                    }
                    else
                    {
                        if (strcmp(racc.status, "inactive") == 0)
                        {
                            SetConsoleTextAttribute(hConsole, 12);
                            printf("The reciver account is not active! \n");
                            SetConsoleTextAttribute(hConsole, 7);
                            return 0;
                        }
                        if (Save(&racc,t,&sacc,t) == 1)
                        {
                            sacc.balance -= t;
                            racc.balance += t;
                            LOAD(search);
                            sptr = fopen(sfilename, "a");
                            rptr = fopen(rfilename, "a");
                            if (!sptr || !rptr)
                            {
                                SetConsoleTextAttribute(hConsole, 12);
                                printf("Error in opening the file\n");
                                SetConsoleTextAttribute(hConsole, 7);
                                return -1;
                            }
                            fprintf(rptr, "RF:%.2f \n", t);
                            fprintf(sptr, "TT:%.2f \n", t);
                            SetConsoleTextAttribute(hConsole, 2);
                            printf("The transaction is saved successfully \n");
                            SetConsoleTextAttribute(hConsole, 7);
                            fclose(sptr);
                            fclose(rptr);
                        }
                        else
                        {
                            SetConsoleTextAttribute(hConsole, 12);
                            printf("The transaction is not saved \n");
                            SetConsoleTextAttribute(hConsole, 7);
                        }
                    }
                }
            }
        }
    }
}

void Report()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    int j,c;
    int k =0;
    int counter = 0;
    int flag = 1;
    double dollars;
    char *token;
    char filename[50];
    char money[50];
    char operation[5];
    char accNumber[50];
    char transactions[MAX_Tran][50];
    char buffer[MAX_Tran][50];

    SetConsoleTextAttribute(hConsole, 3);
    printf("Enter the account number: ");
    SetConsoleTextAttribute(hConsole, 7);
    fgets(accNumber, 50, stdin);
    trim(accNumber);
    accNumber[strcspn(accNumber, "\n")] = '\0';
    accNumber[strcspn(accNumber, "\r")] = '\0';


        if (!onlyDigit(accNumber))
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Invalid Input! Digits Only.\n");
            SetConsoleTextAttribute(hConsole, 7);
            return;
        }

    int index = Search(0,accNumber);
    if(index == -1)

    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Account not found");
        SetConsoleTextAttribute(hConsole, 7);
        return;
    }

    info account = LOAD(index);
    sprintf(filename, "%s.txt", accNumber);
    FILE *fr = fopen(filename, "r");

    if (!fr)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("File error\n");
        SetConsoleTextAttribute(hConsole, 7);
        return;
    }

    while(fgets(buffer[counter],MAX_Tran,fr) != NULL)
        counter ++;

    for (j = counter - 1; j >= 0 && k < 5; j--)

    {
        strcpy(transactions[k], buffer[j]);
        k++;
    }

    for(c=k-1; c>=0; c--)
    {
        token = strtok(transactions[c], ":");
        strcpy(operation, token);

        token = strtok(NULL, "\n");
        strcpy(money, token);
        dollars = atof(money);
        SetConsoleTextAttribute(hConsole, 7);
        if(strcmp(operation,"D") == 0)
        {
            SetConsoleTextAttribute(hConsole, 10);
            printf("Deposit: ");
            SetConsoleTextAttribute(hConsole, 7);
            printf("%.2lf\n",dollars);
            flag = 0;
        }

        else if(strcmp(operation,"W") == 0)
        {
            SetConsoleTextAttribute(hConsole, 10);
            printf("Withdrawal: ");
            SetConsoleTextAttribute(hConsole, 7);
            printf("%.2lf\n",dollars);
            flag = 0;

        }

        else if(strcmp(operation,"TT") == 0)
        {
            SetConsoleTextAttribute(hConsole, 10);
            printf("Amount of money ");
            SetConsoleTextAttribute(hConsole, 14);
            printf("transfered: ");
            SetConsoleTextAttribute(hConsole, 7);
            printf("%.2lf\n",dollars);
            flag = 0;

        }

        else if(strcmp(operation,"RF") == 0)
        {
            SetConsoleTextAttribute(hConsole, 10);
            printf("Amount of money ");
            SetConsoleTextAttribute(hConsole, 14);
            printf("recieved: ");
            SetConsoleTextAttribute(hConsole, 7);
            printf("%.2lf\n",dollars);
            flag = 0;

        }





    }
    if(flag)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("No transactions made yet");
        SetConsoleTextAttribute(hConsole, 7);
    }
    if(strcmp(account.status,"inactive")==0)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("\nAccount is inactive");
    }
    SetConsoleTextAttribute(hConsole, 10);
    printf("\nTotal Balance: ");
    SetConsoleTextAttribute(hConsole, 7);
    printf("%.2lf\n",account.balance);

    fclose(fr);
}

void PRINT()
{
    int flag = 0;
    int count=0;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    info *acc;
    char n[10];
    FILE *fr = fopen("accounts.txt", "r");
    if (!fr)
    {
       SetConsoleTextAttribute(hConsole, 12);
        printf("File error\n");
        SetConsoleTextAttribute(hConsole, 7);
        return ;
    }

    char str[200];
    while (fgets(str, sizeof(str), fr))
        count++;
    fclose(fr);

    while (1) {
    SetConsoleTextAttribute(hConsole, 3);
    printf("Type 1 for name\nType 2 for balance\nType 3 for date opened\nType 4 for status\n");
    printf("Enter desired order: ");
    SetConsoleTextAttribute(hConsole, 7);

    if (fgets(n, sizeof(n), stdin) == NULL) continue;

    n[strcspn(n, "\n")] = '\0';
    trim(n);

    if (strcmp(n, "1") == 0) { printf("Accounts sorted by names:\n");  acc = sortByName(count); flag = 1; break; }
    else if (strcmp(n, "2") == 0) { printf("Accounts sorted by balance:\n"); acc = sortByBalance(count); flag = 1; break; }
    else if (strcmp(n, "3") == 0) { printf("Accounts sorted by date opened:\n"); acc = sortByDateOpened(count); flag = 1; break; }
    else if (strcmp(n, "4") == 0) { printf("Accounts sorted by status:\n");  acc = sortByStatus(count); flag = 1; break; }
    else {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Invalid input! Please enter 1, 2, 3, or 4.\n\n");
        SetConsoleTextAttribute(hConsole, 7);
    }
}


    if(flag)
    {
        for (int i = 0; i < count ; i++)
        {
            info account = acc[i];
            printf("Account Number : %s \n", account.accNumber);
            printf("Name : %s\n", account.name);
            printf("E-mail : %s\n", account.email);
            printf("Balance : %.2f\n", account.balance);
            printf("Mobile: %s\n", account.mobile);
            printDate(account);

            if (strcmp(account.status, "active") == 0)
            {
                SetConsoleTextAttribute(hConsole, 2);
                printf("Status: %s\n", account.status);
                SetConsoleTextAttribute(hConsole, 7);
            }
            else
            {
                SetConsoleTextAttribute(hConsole, 12);
                printf("Status: %s\n", account.status);
                SetConsoleTextAttribute(hConsole, 7);
            }

            printf("\n");
        }
    }
    free(acc);
}

void printDate(info acc)
{
    switch(acc.date.month)
    {
    case 1:
        printf("Date Opened : January %d\n", acc.date.year);
        break;
    case 2:
        printf("Date Opened : February %d\n", acc.date.year);
        break;
    case 3:
        printf("Date Opened : March %d\n", acc.date.year);
        break;
    case 4:
        printf("Date Opened : April %d\n", acc.date.year);
        break;
    case 5:
        printf("Date Opened : May %d\n", acc.date.year);
        break;
    case 6:
        printf("Date Opened : June %d\n", acc.date.year);
        break;
    case 7:
        printf("Date Opened : July %d\n", acc.date.year);
        break;
    case 8:
        printf("Date Opened : August %d\n", acc.date.year);
        break;
    case 9:
        printf("Date Opened : September %d\n", acc.date.year);
        break;
    case 10:
        printf("Date Opened : October %d\n", acc.date.year);
        break;
    case 11:
        printf("Date Opened : November %d\n", acc.date.year);
        break;
    case 12:
        printf("Date Opened : December %d\n", acc.date.year);
        break;
    default:
        printf("Month Not found\n");

    }
}

void strtolower(char *s)
{
    for(int i = 0; s[i]; i++)
        s[i] = tolower((unsigned char)s[i]);
}

void trim(char *s)
{
    // remove trailing newline/space
    int len = strlen(s);
    while(len > 0 && (s[len-1]==' ' || s[len-1]=='\n' || s[len-1]=='\r'))
        s[--len] = '\0';

    // remove leading spaces
    int start = 0;
    while(s[start] == ' ') start++;
    if(start > 0)
        memmove(s, s + start, len - start + 1); // +1 for '\0'
}

int compareByName(const void *a, const void *b)
{
    const info *acc1 = (const info *)a;
    const info *acc2 = (const info *)b;

    return strcasecmp(acc1->name, acc2->name);
}

info* sortByName(int count)
{
    info *accounts = malloc(sizeof(info) * count);
    if (!accounts)
    {
        printf("Memory allocation failed\n");
        return accounts;
    }

    // Load accounts
    for (int i = 0; i < count; i++)
    {
        accounts[i] = LOAD(i);
    }

    // Sort by name
    qsort(accounts, count, sizeof(info), compareByName);

    return accounts;
}

info* sortByBalance(int count)
{
    info *accounts = malloc(sizeof(info) * (count));
    if (!accounts)
    {
        printf("Memory allocation failed\n");
        return accounts;
    }

    // Load each account
    for (int i = 0; i < count; i++)
    {
        accounts[i] = LOAD(i);
    }

    // Sort by balance
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            double b1 = accounts[j].balance;
            double b2 = accounts[j + 1].balance;

            if (b1 > b2)
            {
                info tempAcc = accounts[j];
                accounts[j] = accounts[j + 1];
                accounts[j + 1] = tempAcc;
            }
        }
    }
    return accounts;
}

info* sortByDateOpened(int count)
{
    info *accounts = malloc(sizeof(info) * (count));
    if (!accounts)
    {
        printf("Memory allocation failed\n");
        return accounts;
    }

    // Load each account
    for (int i = 0; i < count; i++)
    {
        accounts[i] = LOAD(i);
    }

    // Sort by dateOpened
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            int d1 = accounts[j].date.year;
            int d2 = accounts[j + 1].date.year;

            if (d1 > d2)
            {
                info tempAcc = accounts[j];
                accounts[j] = accounts[j + 1];
                accounts[j + 1] = tempAcc;
            }
            else if(d1 == d2)
            {
                int m1 = accounts[j].date.month;
                int m2 = accounts[j + 1].date.month;
                if (m1 > m2)
                {
                    info tempAcc = accounts[j];
                    accounts[j] = accounts[j + 1];
                    accounts[j + 1] = tempAcc;
                }
            }
        }
    }
    return accounts;

}

info* sortByStatus(int count)
{
    info* accounts = malloc(sizeof(info) * count);
    if (!accounts)
    {
        printf("Memory allocation failed\n");
        return accounts;
    }

    // Load each account
    for (int i = 0; i < count; i++)
    {
        accounts[i] = LOAD(i);
        trim(accounts[i].status);  // <-- use accounts[i]
    }

    // Bubble sort: move "inactive" accounts to the end
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            // Swap if the current is active and next is inactive
            if (strcmp(accounts[j].status, "inactive") == 0 &&
                    strcmp(accounts[j + 1].status, "inactive") != 0)
            {
                info tempAcc = accounts[j];
                accounts[j] = accounts[j + 1];
                accounts[j + 1] = tempAcc;
            }
        }
    }

    return accounts;
}

void changeStatus()
{

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    int c;
    fptr = fopen("accounts.txt","r");
    char answer[10];
    if(fptr == NULL )
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Error in opening the file!");
        return;
    }

    char accNumber1[50];
    int line1;

        while(1){
        SetConsoleTextAttribute(hConsole, 3);
        printf("Enter Account Number: ");
        SetConsoleTextAttribute(hConsole, 7);
        fgets(accNumber1, sizeof(accNumber1), stdin);
        accNumber1[strcspn(accNumber1, "\n")] = '\0';
        SetConsoleTextAttribute(hConsole, 12);
        if (!onlyDigit(accNumber1))
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Invalid Input! Digits Only.\n");
            SetConsoleTextAttribute(hConsole, 7);
        }
        else if (!checkLength(accNumber1, 10))
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Account Number Must Be 10 Digits.\n");
            SetConsoleTextAttribute(hConsole, 7);
        }
        else break;
        }
        int pos = Search(0, accNumber1);
        if (pos == -1)
        {
            printf("Error: Account Doesn't Exist.\n");
            return;
        }
        else
        {
            line1 = pos;
        }
        while(1){
        SetConsoleTextAttribute(hConsole, 3);
        printf("Enter 1 To Activate Or 0 To Deactivate: ");
        SetConsoleTextAttribute(hConsole, 7);
        fgets(answer,sizeof(answer),stdin);
        answer[strcspn(answer, "\n")] = '\0';
        if(strcmp(answer, "1") != 0 && strcmp(answer, "0") != 0){
        SetConsoleTextAttribute(hConsole, 12);
        printf("Invalid input \n");
        SetConsoleTextAttribute(hConsole, 7);

        }
        else break;
}






    char str1[1024];
    int i=0;
    int Status=0;
    int flag;
    fclose(fptr);
    if (Save(NULL,0,NULL,0)!=1)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Changes Discarded.\n");
        SetConsoleTextAttribute(hConsole, 7);

        return;
    }

    status=fopen("changestatus.txt","w");
    if(status==NULL)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Error in opening the file!");
        return;
    }
    fptr = fopen("accounts.txt","r");
    while (fgets(str1, sizeof(str1), fptr))
    {
        if (i == line1)
        {
            sscanf(str1,
                   "%[^,],%[^,],%[^,],%lf,%[^,],%d-%d,%[^\n]",
                   acc.accNumber, acc.name, acc.email,
                   &acc.balance, acc.mobile,
                   &acc.date.month, &acc.date.year,
                   acc.status);

            if (strcmp(answer,"1")==0 && strcmp(acc.status, "active") == 0)
            {
                SetConsoleTextAttribute(hConsole, 12);
                printf("Error: Account Is Already Active!\n");
                SetConsoleTextAttribute(hConsole, 7);
                Status = 1;
            }
            else if (strcmp(answer,"0")==0 && strcmp(acc.status, "inactive") == 0)
            {
                SetConsoleTextAttribute(hConsole, 12);
                printf("Error: Account Is Already Inactive.\n");
                SetConsoleTextAttribute(hConsole, 7);
                Status = 1;
            }
            else
            {
                strcpy(acc.status, strcmp(answer,"1")==0 ? "active" : "inactive");
            }

            fprintf(status,
                    "%s,%s,%s,%.2lf,%s,%d-%d,%s\n",
                    acc.accNumber, acc.name, acc.email,
                    acc.balance, acc.mobile,
                    acc.date.month, acc.date.year,
                    acc.status);
        }
        else
        {
            fputs(str1, status);
        }
        i++;
    }
    fclose(fptr);
    fclose(status);
    if (Status)
    {
        remove("changestatus.txt");
        return;
    }
    remove("accounts.txt");
    rename("changestatus.txt", "accounts.txt");
    SetConsoleTextAttribute(hConsole, 10);
    printf("Status Changed Successfully.\n");
    SetConsoleTextAttribute(hConsole, 7);
}

void modifyAccount()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    FILE *fptr = fopen("accounts.txt","r");
    if(fptr == NULL)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Error in opening the file!");
        SetConsoleTextAttribute(hConsole, 7);
        return;
    }

    char accNumber2[50];
    int line2;

    // Get account number
    while(1)
    {
        SetConsoleTextAttribute(hConsole, 3);
        printf("Enter Account Number: ");
        SetConsoleTextAttribute(hConsole, 7);

        fgets(accNumber2, sizeof(accNumber2), stdin);
        accNumber2[strcspn(accNumber2, "\n")] = '\0';

        if (!onlyDigit(accNumber2))
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Invalid Input! Digits Only.\n");
            SetConsoleTextAttribute(hConsole, 7);
        }
        else if (!checkLength(accNumber2, 10))
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Account Number Must Be 10 Digits.\n");
            SetConsoleTextAttribute(hConsole, 7);
        }
        else
            break;
    }

    int pos = Search(0, accNumber2);
    if (pos == -1)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Error: Account Doesn't Exist.\n");
        SetConsoleTextAttribute(hConsole, 7);
        fclose(fptr);
        return;
    }
    line2 = pos;

    // Input new values
    char name[50], email[50], mobile[20], str2[1024];

    // Name
    while(1)
    {
        SetConsoleTextAttribute(hConsole, 3);
        printf("Enter New Name: ");
        SetConsoleTextAttribute(hConsole, 7);
        fgets(name, 50, stdin);
        name[strcspn(name, "\n")] = '\0';

        int valid=1;
        for(int i=0; name[i]; i++)
            if(!isalpha(name[i]) && name[i]!=' ')
                valid=0;

        if(valid) break;
        SetConsoleTextAttribute(hConsole, 12);
        printf("Invalid Input! Letters Only.\n");
        SetConsoleTextAttribute(hConsole, 7);
    }

    // Email
    while (1)
    {
        SetConsoleTextAttribute(hConsole, 3);
        printf("Enter New Email: ");
        SetConsoleTextAttribute(hConsole, 7);
        fgets(email, sizeof(email), stdin);
        email[strcspn(email, "\n")] = '\0';

        if (checkEmail(email)) break;
        SetConsoleTextAttribute(hConsole, 12);
        printf("Invalid Input.\n");
        SetConsoleTextAttribute(hConsole, 7);
    }

    // Mobile
    while(1)
    {
        SetConsoleTextAttribute(hConsole, 3);
        printf("Enter New Mobile Number: ");
        SetConsoleTextAttribute(hConsole, 7);
        fgets(mobile, sizeof(mobile), stdin);
        mobile[strcspn(mobile, "\n")] = '\0';

        if (onlyDigit(mobile) && checkLength(mobile, 11)) break;
        SetConsoleTextAttribute(hConsole, 12);
        printf("Invalid Input.\n");
        SetConsoleTextAttribute(hConsole, 7);
    }

    fclose(fptr); // close old file before any writes

    // Confirm save
    if (Save(NULL,0,NULL,0)!=1)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Changes Discarded\n");
        return;
    }

    // Open updated accounts.txt
    fptr = fopen("accounts.txt","r");
    if(!fptr)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Error opening accounts.txt after save\n");
        SetConsoleTextAttribute(hConsole, 7);
        return;
    }

    modify = fopen("modify.txt","w");
    if(!modify)
    {
        fclose(fptr);
        return;
    }

    int j = 0;
    while(fgets(str2, sizeof(str2), fptr))
    {
        if (j == line2)
        {
            sscanf(str2,"%[^,],%*[^,],%*[^,],%lf,%*[^,],%d-%d,%[^\n]",
                   acc.accNumber,&acc.balance,&acc.date.month,
                   &acc.date.year,acc.status);

            fprintf(modify,"%s,%s,%s,%.2lf,%s,%d-%d,%s\n",
                    acc.accNumber,name,email,acc.balance,mobile,
                    acc.date.month,acc.date.year,acc.status);
        }
        else
            fputs(str2, modify);

        j++;
    }

    fclose(fptr);
    fclose(modify);

    // Replace original file safely
    if(remove("accounts.txt") != 0)
        perror("Error deleting original file");

    if(rename("modify.txt","accounts.txt") != 0)
    {
        perror("Error renaming modify file");
        remove("modify.txt"); // cleanup
    }

    SetConsoleTextAttribute(hConsole, 2);
    printf("Account Modified Successfully\n");
    SetConsoleTextAttribute(hConsole, 7);
}

void addAccount()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    fptr = fopen("accounts.txt","a");
    if(fptr == NULL)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Error in opening the file!");
        SetConsoleTextAttribute(hConsole, 7);
        return;
    }
    SetConsoleTextAttribute(hConsole, 3);
    char pass[50];

    //time
    time_t rawTime = time(NULL);
    struct tm *info = localtime(&rawTime);

    acc.date.month = info->tm_mon + 1;      // Months are 0-11
    acc.date.year = info->tm_year + 1900;
    // Format the date
    //account Number
    while (1)
    {
        SetConsoleTextAttribute(hConsole, 3);
        printf("Enter Account Number: ");
        SetConsoleTextAttribute(hConsole, 7);
        fgets(acc.accNumber, sizeof(acc.accNumber), stdin);
        acc.accNumber[strcspn(acc.accNumber, "\n")] = '\0';

        if (!onlyDigit(acc.accNumber))
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Invalid Input! Digits Only.\n");
            SetConsoleTextAttribute(hConsole, 7);
        }
        else if (!checkLength(acc.accNumber, 10))
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Account Number Must Be 10 Digits.\n");
            SetConsoleTextAttribute(hConsole, 7);
        }
        else if (Search(0,acc.accNumber)!=-1)
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Error: Account Number Already Exists.\n");
            SetConsoleTextAttribute(hConsole, 7);
        }
        else
        {
            break;
        }
    }
//name
    while(1)
    {

        SetConsoleTextAttribute(hConsole, 3);
        printf("Enter Name: ");
        SetConsoleTextAttribute(hConsole, 7);
        fgets(acc.name, 50, stdin);
        acc.name[strcspn(acc.name, "\n")] = '\0';
        int valid=1;
        int i;
        for(i=0; acc.name[i]!='\0'; i++)
        {
            if(!isalpha(acc.name[i])&& acc.name[i] != ' ')
            {
                valid=0;
                break;
            }
        }
        if (valid)
            break;
        SetConsoleTextAttribute(hConsole, 12);
        printf("Invalid Input! Letters Only.\n");
        SetConsoleTextAttribute(hConsole, 7);
    }
    //email
    while (1)
    {
        SetConsoleTextAttribute(hConsole, 3);
        printf("Enter Email: ");
        SetConsoleTextAttribute(hConsole, 7);
        fgets(acc.email, sizeof(acc.email), stdin);
        acc.email[strcspn(acc.email, "\n")] = '\0';

        if (checkEmail(acc.email))
            break;

        SetConsoleTextAttribute(hConsole, 12);
        printf("Invalid Input.\n");
        SetConsoleTextAttribute(hConsole, 7);

    }



    //mobile number

    while (1)
    {
        SetConsoleTextAttribute(hConsole,3);
        printf("Enter Mobile Number: ");
        SetConsoleTextAttribute(hConsole, 7);
        fgets(acc.mobile, sizeof(acc.mobile), stdin);
        acc.mobile[strcspn(acc.mobile, "\n")] = '\0';

        if (onlyDigit(acc.mobile) && checkLength(acc.mobile, 11))
            break;
        SetConsoleTextAttribute(hConsole, 12);
        printf("Invalid Input.\n");
        SetConsoleTextAttribute(hConsole, 7);

    }


    SetConsoleTextAttribute(hConsole, 3);
    //status
    strcpy(acc.status, "active");

    //balance
    char balanceString[50];
    while (1)
    {
        SetConsoleTextAttribute(hConsole, 3);
        printf("Enter Balance: ");
        SetConsoleTextAttribute(hConsole, 7);
        fgets(balanceString, 50, stdin);
        balanceString[strcspn(balanceString, "\n")] = '\0';

        if (!validateBalance(balanceString))
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Invalid Balance Format.\n");
            SetConsoleTextAttribute(hConsole, 7);

            continue;
        }

        acc.balance = atof(balanceString);
        break;
    }
    int flag;
    char filename[30];
    SetConsoleTextAttribute(hConsole, 2);
    SetConsoleTextAttribute(hConsole, 7);
    if(Save(NULL,0,NULL,0)==1)
    {

        fprintf(fptr,"%s,%s,%s,%lf,%s,%d-%d,%s\n",acc.accNumber,acc.name,acc.email,acc.balance,acc.mobile,acc.date.month, acc.date.year,acc.status);
        fclose(fptr);
        SetConsoleTextAttribute(hConsole, 2);
        printf("Account Added Successfully\n");
        SetConsoleTextAttribute(hConsole, 7);
        sprintf(filename,"%s.txt", acc.accNumber);
        ptr2=fopen(filename,"w");
        if(ptr2==NULL)
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Error in opening the file!");
            SetConsoleTextAttribute(hConsole, 7);
            return;

        }

    }
    else
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Changes Discarded");
        SetConsoleTextAttribute(hConsole, 7);
    }


    fclose(fptr);
    SetConsoleTextAttribute(hConsole, 3);


}

int checkEmail(const char *s)
{

    char * at=strchr(s, '@');
    char * dot= strchr(s, '.');
    if(strchr(s,' ')!=NULL)
        return 0;
    if(at==NULL||dot==NULL)
        return 0;
    if(at>dot)
        return 0;
    if(at+1==dot||dot+1==at)
        return 0;
    if (*(dot + 1) == '\0')
        return 0;
    return 1;
}

int onlyDigit(const char *s)
{
    int i;

    if (s[0] == '\0')
        return 0;

    for (i = 0; s[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)s[i]))
            return 0;
    }
    return 1;
}

int checkLength(const char *s,int length)
{
    return strlen(s) == length;

}

int validateBalance(const char *s)
{


    char *intPart;
    char *decimalPart;
    char temp[50];
    strcpy(temp, s);
    intPart=strtok(temp,".");
    decimalPart=strtok(NULL,".");
    if(s[0]=='\0')
        return 0;
    if(strtok(NULL,".")!=NULL)
        return 0;
    if (!onlyDigit(intPart))
        return 0;
    if (decimalPart != NULL && !onlyDigit(decimalPart))
        return 0;
    if(s[0]=='-1')
        return 0;
    return 1;


}

void Delete()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    FILE *fptr = fopen("accounts.txt", "r");
    if (fptr == NULL)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Error opening file!\n");
        SetConsoleTextAttribute(hConsole, 7);
        return;
    }

    char accNumber[50];
    int line;
    while (1)
    {
        SetConsoleTextAttribute(hConsole, 3);
        printf("Enter Account Number To Delete: ");
        SetConsoleTextAttribute(hConsole, 7);

        fgets(accNumber, sizeof(accNumber), stdin);
        accNumber[strcspn(accNumber, "\n")] = '\0';

        if (!onlyDigit(accNumber))
        {
            printf("Invalid Input! Digits Only.\n");
        }
        else if (!checkLength(accNumber, 10))
        {
            printf("Account Number Must Be 10 Digits.\n");
        }
        else
        {
            int pos = Search(0, accNumber);
            if (pos == -1)
                printf("Error: Account Doesn't Exist.\n");
            else
            {
                line = pos;
                break;
            }
        }
    }

    info acc1 = LOAD(line);

    if (acc1.balance != 0)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("ERROR: Balance Must Be 0 $\n");
        SetConsoleTextAttribute(hConsole, 7);
        fclose(fptr);
        return;
    }

    int flag;


    if (Save(NULL,0,NULL,0)!=1)
    {
        printf("Changes Discarded\n");
        fclose(fptr);
        return;
    }

    FILE *ptr = fopen("temp.txt", "w");
    if (ptr == NULL)
    {
        printf("Error creating temp file!\n");
        fclose(fptr);
        return;
    }

    char str[1024];
    int i = 0;

    while (fgets(str, sizeof(str), fptr))
    {
        if (i != line)
            fputs(str, ptr);
        i++;
    }
    char filename1[30];
    sprintf(filename1,"%s.txt",accNumber);
    remove(filename1);

    fclose(fptr);
    fclose(ptr);

    remove("accounts.txt");
    rename("temp.txt", "accounts.txt");

    SetConsoleTextAttribute(hConsole, 10);
    printf("Account Deleted Successfully\n");
    SetConsoleTextAttribute(hConsole, 7);
}

void deletemultiple()
{
    char filename1[50];
    char buffer[50];
    char arr[200];
    info account;
    int x = 0, month, year, flag = 0, i = 0;

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    FILE *fr = fopen("accounts.txt", "r");
    if (!fr)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Error: accounts.txt not found!\n");
        SetConsoleTextAttribute(hConsole, 7);
        return;
    }

    FILE *fw = fopen("accountsmod.txt", "w");
    if (!fw)
    {
        SetConsoleTextAttribute(hConsole, 12);
        printf("Error creating temporary file!\n");
        SetConsoleTextAttribute(hConsole, 7);
        fclose(fr);
        return;
    }

    // Display options
    SetConsoleTextAttribute(hConsole, 15);
    printf("Please select one of these options:\n");
    SetConsoleTextAttribute(hConsole, 4);
    printf("1. DELETE BY DATE\t\t2. DELETE INACTIVE ACCOUNTS\n");
    SetConsoleTextAttribute(hConsole, 7);

    while (1)
    {
        printf("Enter option (1 or 2): ");
        if (!fgets(buffer, sizeof(buffer), stdin))
            continue;
        if (sscanf(buffer, "%d", &x) != 1 || (x != 1 && x != 2))
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("Invalid input! Try again.\n");
            SetConsoleTextAttribute(hConsole, 7);
        }
        else
            break;
    }

    if (x == 1) // DELETE BY DATE
    {
        while (1)
        {
            printf("Enter month (1-12): ");
            if (!fgets(buffer, sizeof(buffer), stdin))
                continue;
            if (sscanf(buffer, "%d", &month) != 1 || month < 1 || month > 12)
            {
                SetConsoleTextAttribute(hConsole, 12);
                printf("Invalid month!\n");
                SetConsoleTextAttribute(hConsole, 7);
            }
            else
                break;
        }

        while (1)
        {
            printf("Enter year (e.g., 2025): ");
            if (!fgets(buffer, sizeof(buffer), stdin))
                continue;
            if (sscanf(buffer, "%d", &year) != 1 || year < 1900)
            {
                SetConsoleTextAttribute(hConsole, 12);
                printf("Invalid year!\n");
                SetConsoleTextAttribute(hConsole, 7);
            }
            else
                break;
        }

        i = 0;
        while (fgets(arr, sizeof(arr), fr))
        {
            account = LOAD(i++);
            if (account.date.month == month && account.date.year == year && account.balance == 0)
            {
                flag = 1;
                SetConsoleTextAttribute(hConsole, 10);
                printf("Account %s deleted successfully.\n", account.accNumber);
                SetConsoleTextAttribute(hConsole, 7);

                sprintf(filename1, "%s.txt", account.accNumber);
                remove(filename1);
            }
            else
            {
                fputs(arr, fw);
            }
        }

        if (!flag)
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("No accounts found with the given date.\n");
            SetConsoleTextAttribute(hConsole, 7);
        }
    }
    else if (x == 2) // DELETE INACTIVE ACCOUNTS
    {
        time_t rawTime = time(NULL);
        struct tm *now = localtime(&rawTime);
        int currentMonth = now->tm_mon + 1;
        int currentYear = now->tm_year + 1900;

        i = 0;
        while (fgets(arr, sizeof(arr), fr))
        {
            account = LOAD(i++);
            int inactive = (strcmp(account.status, "inactive") == 0);
            int olderThan3Months = ((currentYear * 12 + currentMonth) - (account.date.year * 12 + account.date.month)) >= 3;

            if (inactive && olderThan3Months && account.balance == 0)
            {
                flag = 1;
                SetConsoleTextAttribute(hConsole, 10);
                printf("Account %s deleted successfully.\n", account.accNumber);
                SetConsoleTextAttribute(hConsole, 7);

                sprintf(filename1, "%s.txt", account.accNumber);
                remove(filename1);
            }
            else
            {
                fputs(arr, fw);
            }
        }

        if (!flag)
        {
            SetConsoleTextAttribute(hConsole, 12);
            printf("No inactive accounts older than 3 months with zero balance found.\n");
            SetConsoleTextAttribute(hConsole, 7);
        }
    }

    // Close files and update accounts.txt safely
    fclose(fr);
    fclose(fw);

    remove("accounts.txt");
    rename("accountsmod.txt", "accounts.txt");
}


