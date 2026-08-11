#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_TRANSACTIONS 50
#define MIN_BALANCE 1000

// ---------------- STRUCTURE ----------------
struct Account
{
    char name[50], address[100], phone[11], accNo[13], password[50], accountType[20];
    float balance, loanAmount;
    char transactions[MAX_TRANSACTIONS][100];
    int transactionCount;
};

// ---------------- GLOBAL VARIABLES ----------------
struct Account users[MAX_USERS];
int userCount = 0;
long long accountGenerator = 100000000001;

// ---------------- FUNCTION DECLARATIONS ----------------
void mainMenu();
void adminPanel();
void userLogin();
void userPanel(int userIndex);

void createAccount();
void modifyAccount();
void closeAccount();
void viewAllAccounts();
void searchAccount();
void systemLedger();
void addInterest();

void checkBalance(int userIndex);
void depositFunds(int userIndex);
void withdrawFunds(int userIndex);
void transferFunds(int userIndex);
void transactionHistory(int userIndex);
void atmSimulation(int userIndex);
void loanModule(int userIndex);
void viewProfile(int userIndex);

void saveAccounts();
void loadAccounts();
void updateAccountGenerator();

int findAccount(char accNo[]), validatePassword(char password[]), generateOTP();

// ---------------- SAVE FILE ----------------
void saveAccounts()
{
    FILE *fp;
    fp = fopen("accounts.dat", "wb");
    if(fp == NULL)
    {
        printf("File Error!\n");
        return;
    }
    fwrite(&userCount, sizeof(int), 1, fp);
    fwrite(users, sizeof(struct Account), userCount, fp);
    fclose(fp);
}

// ---------------- LOAD FILE ----------------
void loadAccounts()
{
    FILE *fp;
    fp = fopen("accounts.dat", "rb");
    if(fp == NULL)
    {
        return;
    }
    fread(&userCount, sizeof(int), 1, fp);
    if(userCount < 0 || userCount > MAX_USERS)
    {
        userCount = 0;
        fclose(fp);
        return;
    }
    fread(users, sizeof(struct Account), userCount, fp);
    fclose(fp);
}

// ---------------- UPDATE ACCOUNT GENERATOR ----------------
void updateAccountGenerator()
{
    int i;
    long long maxAccount = 100000000000;
    for(i = 0; i < userCount; i++)
    {
        long long currentAccount;
        currentAccount = atoll(users[i].accNo);
        if(currentAccount > maxAccount)
        {
            maxAccount = currentAccount;
        }
    }
    accountGenerator = maxAccount + 1;
}

// ---------------- FIND ACCOUNT ----------------
int findAccount(char accNo[])
{
    int i;
    for(i = 0; i < userCount; i++)
    {
        if(strcmp(users[i].accNo, accNo) == 0)
        {
            return i;
        }
    }
    return -1;
}

// ---------------- PASSWORD VALIDATION ----------------
int validatePassword(char password[])
{
    int i, upper = 0, lower = 0, digit = 0, symbol = 0;
    if(strlen(password) < 12)
    {
        return 0;
    }
    for(i = 0; i < strlen(password); i++)
    {
        if(password[i] >= 'A' && password[i] <= 'Z')
        {
            upper = 1;
        }
        else if(password[i] >= 'a' && password[i] <= 'z')
        {
            lower = 1;
        }
        else if(password[i] >= '0' && password[i] <= '9')
        {
            digit = 1;
        }
        else
        {
            symbol = 1;
        }
    }
    return upper && lower && digit && symbol;
}

// ---------------- OTP GENERATION ----------------
int generateOTP()
{
    return rand() % 900000 + 100000;
}

// ---------------- MAIN FUNCTION ----------------
int main()
{
    srand(time(NULL));
    loadAccounts();
    updateAccountGenerator();
    mainMenu();
    return 0;
}

// ---------------- MAIN MENU ----------------
void mainMenu()
{
    int choice;
    char username[20], password[50];
    while(1)
    {
        printf("\n========== BANK MANAGEMENT SYSTEM ==========\n");
        printf("1. Admin\n2. User\n3. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1:
                printf("\n========== ADMIN LOGIN ==========\n");
                printf("Enter Username: ");
                scanf("%s", username);
                printf("Enter Password: ");
                scanf("%s", password);
                if(strcmp(username, "admin") == 0 && strcmp(password, "Admin@123") == 0)
                {
                    printf("Login Successful!\n");
                    adminPanel();
                }
                else
                {
                    printf("Invalid Username or Password!\n");
                }
                break;
            case 2:
                userLogin();
                break;
            case 3:
                saveAccounts();
                printf("Thank You!\n");
                exit(0);
            default:
                printf("Invalid Choice!\n");
        }
    }
}

// ---------------- ADMIN PANEL ----------------
void adminPanel()
{
    int choice;
    while(1)
    {
        printf("\n========== ADMIN PANEL ==========\n");
        printf("1. Create New Account\n2. Modify Account\n3. Close Account\n4. View All Accounts\n5. Search Account\n6. System Ledger\n7. Add Interest\n8. Back\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1:
                createAccount();
                break;
            case 2:
                modifyAccount();
                break;
            case 3:
                closeAccount();
                break;
            case 4:
                viewAllAccounts();
                break;
            case 5:
                searchAccount();
                break;
            case 6:
                systemLedger();
                break;
            case 7:
                addInterest();
                break;
            case 8:
                return;
            default:
                printf("Invalid Choice!\n");
        }
    }
}

// ---------------- CREATE ACCOUNT ----------------
void createAccount()
{
    int i, typeChoice;
    if(userCount >= MAX_USERS)
    {  printf("Maximum Account Limit Reached!\n");
        return;
    }
    printf("\nEnter Customer Name: ");
    scanf(" %[^\n]", users[userCount].name);
    printf("Enter Address: ");
    scanf(" %[^\n]", users[userCount].address);

    // ---------------- PHONE VALIDATION ----------------
    while(1)
    {
        int valid = 1;
        printf("Enter 10 Digit Phone Number: ");
        scanf("%10s", users[userCount].phone);
        if(strlen(users[userCount].phone) != 10)
        {
            valid = 0;
        }
        for(i = 0; i < strlen(users[userCount].phone); i++)
        {
            if(users[userCount].phone[i] < '0' || users[userCount].phone[i] > '9')
            {
                valid = 0;
                break;
            }
        }
        if(valid)
        {
            break;
        }
        printf("Invalid Phone Number!\n");
    }

    // ---------------- ACCOUNT NUMBER ----------------
    sprintf(users[userCount].accNo, "%lld", accountGenerator++);
    printf("Generated Account Number: %s\n", users[userCount].accNo);
           
    // ---------------- ACCOUNT TYPE ----------------
    printf("\nSelect Account Type\n");
    printf("1. Savings\n2. Current\n3. Fixed Deposit\n");
    printf("Enter Choice: ");
    scanf("%d", &typeChoice);
    switch(typeChoice)
    {
        case 1:
            strcpy(users[userCount].accountType, "Savings");
            break;
        case 2:
            strcpy(users[userCount].accountType,"Current");
            break;
        case 3:
            strcpy(users[userCount].accountType, "Fixed Deposit");
            break;
        default:
            strcpy(users[userCount].accountType, "Savings");
            printf("Invalid choice. Savings selected.\n");
    }
    
    // ---------------- PASSWORD ----------------
    while(1)
    { printf("Create Strong Password: ");
         scanf("%49s", users[userCount].password);
        if(validatePassword(users[userCount].password))
        {
            break;
        }
        printf("Weak Password!\n");
        printf("Password must contain:\n");
        printf("- At least 12 characters\n");
        printf("- Uppercase letter\n");
        printf("- Lowercase letter\n");
        printf("- Digit\n");
        printf("- Special symbol\n");
    }

    // ---------------- INITIAL BALANCE ----------------
    while(1)
    {
        printf("Enter Initial Balance: ");
        scanf("%f", &users[userCount].balance);
        if(users[userCount].balance >= 0)
        {
            break;
        }
        printf("Balance cannot be negative!\n");
    }
    users[userCount].loanAmount = 0;
    users[userCount].transactionCount = 0;
    // ---------------- FIRST TRANSACTION ----------------
    sprintf(users[userCount].transactions[users[userCount].transactionCount++], "Account Created with Balance %.2f",users[userCount].balance);
    userCount++;
    saveAccounts();
    printf("Account Created Successfully!\n");
}

// ---------------- MODIFY ACCOUNT ----------------
void modifyAccount()
{
    char accNo[13];
    int u;
    printf("Enter Account Number: ");
    scanf("%12s", accNo);
    u = findAccount(accNo);
    if(u == -1)
    {
        printf("Account Not Found!\n");
        return;
    }
    printf("Enter New Address: ");
    scanf(" %[^\n]", users[u].address);
    printf("Enter New Phone Number: ");
    scanf("%10s", users[u].phone);
    saveAccounts();
    printf("Account Modified Successfully!\n");
}

// ---------------- CLOSE ACCOUNT ----------------
void closeAccount()
{
    char accNo[13];
    int u, i;
    printf("Enter Account Number to Delete: ");
    scanf("%12s", accNo);
    u = findAccount(accNo);
    if(u == -1)
    {  printf("Account Not Found!\n");
        return;
    }
    for(i = u; i < userCount - 1; i++)
    {
        users[i] = users[i + 1];
    }
    userCount--;
    saveAccounts();
    updateAccountGenerator();
    printf("Account Deleted Successfully!\n");
}

// ---------------- VIEW ALL ACCOUNTS ----------------
void viewAllAccounts()
{
    int i;
    printf("\n========== ALL ACCOUNTS ==========\n");
    if(userCount == 0)
    {
        printf("No Accounts Available!\n");
        return;
    }
    for(i = 0; i < userCount; i++)
    {
        printf("\nCustomer Name : %s\n", users[i].name);
        printf("Account Number: %s\n", users[i].accNo);
        printf("Account Type  : %s\n", users[i].accountType);
        printf("Balance       : %.2f\n", users[i].balance);
    }
}

// ---------------- SEARCH ACCOUNT ----------------
void searchAccount()
{
    char accNo[13];
    int u;
    printf("Enter Account Number: ");
    scanf("%12s", accNo);
    u = findAccount(accNo);
    if(u == -1)
    {
        printf("Account Not Found!\n");
        return;
    }
    printf("\n========== ACCOUNT DETAILS ==========\n");
    printf("Name          : %s\n", users[u].name);
    printf("Account Number: %s\n", users[u].accNo);
    printf("Account Type  : %s\n", users[u].accountType);
    printf("Phone Number  : %s\n", users[u].phone);
    printf("Address       : %s\n", users[u].address);
    printf("Balance       : %.2f\n", users[u].balance);
}

// ---------------- SYSTEM LEDGER ----------------
void systemLedger()
{
    int i;
    float total = 0;
    for(i = 0; i < userCount; i++)
    {
        total += users[i].balance;
    }
    printf("\n========== SYSTEM LEDGER ==========\n");
    printf("Total Bank Balance : %.2f\n", total);
}

// ---------------- ADD INTEREST ----------------
void addInterest()
{
    int i;
    for(i = 0; i < userCount; i++)
    {
        float interest;
        interest = users[i].balance * 0.04;
        users[i].balance += interest;
        if(users[i].transactionCount < MAX_TRANSACTIONS)
        {
            sprintf(users[i].transactions[users[i].transactionCount++], "Interest Added %.2f", interest);
        }
    }
    saveAccounts();
    printf("Interest Added Successfully!\n");
}

// ---------------- USER LOGIN ----------------
void userLogin()
{
    char accNo[13], password[50];
    int u;
    printf("\n========== USER LOGIN ==========\n");
    printf("Enter 12 Digit Account Number: ");
    scanf("%12s", accNo);
    printf("Enter Password: ");
    scanf("%49s", password);
    u = findAccount(accNo);
    if(u == -1)
    {   printf("Account Not Found!\n");
        return;
    }
    if(strcmp(users[u].password, password) != 0)
    {   printf("Incorrect Password!\n");
        return;
    }
    int otp, enteredOTP;
    otp = generateOTP();
    printf("Generated OTP: %d\n", otp);
    printf("Enter OTP: ");
    scanf("%d", &enteredOTP);
    if(otp != enteredOTP)
    {   printf("Invalid OTP!\n");
        return;
    }
    printf("Login Successful!\n");
    userPanel(u);
}

// ---------------- USER PANEL ----------------
void userPanel(int userIndex)
{
    int choice;
    while(1)
    {
        printf("\n========== USER PANEL ==========\n");
        printf("1. Check Balance\n2. Deposit Funds\n3. Withdraw Funds\n4. Transfer Funds\n5. View Transaction History\n6. ATM Simulation\n7. Loan Module\n");
		 printf("8. View Profile\n9. Logout\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1:
                checkBalance(userIndex);
                break;
            case 2:
                depositFunds(userIndex);
                break;
            case 3:
                withdrawFunds(userIndex);
                break;
            case 4:
                transferFunds(userIndex);
                break;
            case 5:
                transactionHistory(userIndex);
                break;
            case 6:
                atmSimulation(userIndex);
                break;
            case 7:
                loanModule(userIndex);
                break;
            case 8:
                viewProfile(userIndex);
                break;
            case 9:
                return;
            default:
                printf("Invalid Choice!\n");
        }    }
}

// ---------------- CHECK BALANCE ----------------
void checkBalance(int userIndex)
{  printf("\nCurrent Balance : %.2f\n", users[userIndex].balance);
    if(users[userIndex].balance < MIN_BALANCE)
    {  printf("Warning! Minimum Balance Alert!\n");
    }
}

// ---------------- DEPOSIT FUNDS ----------------
void depositFunds(int userIndex)
{
    float amount;
    printf("Enter Amount to Deposit: ");
    scanf("%f", &amount);
    if(amount <= 0)
    { printf("Invalid Deposit Amount!\n");
      return;
    }
    users[userIndex].balance += amount;
    if(users[userIndex].transactionCount < MAX_TRANSACTIONS)
    {
        sprintf(users[userIndex].transactions[users[userIndex].transactionCount++],  "Deposited %.2f",  amount);
    }
    saveAccounts();
    printf("Amount Deposited Successfully!\n");
}

// ---------------- WITHDRAW FUNDS ----------------
void withdrawFunds(int userIndex)
{
    float amount;
    printf("Enter Amount to Withdraw: ");
    scanf("%f", &amount);
    if(amount <= 0)
    {  printf("Invalid Withdrawal Amount!\n");
        return;
    }
    if(amount > users[userIndex].balance)
    {  printf("Overdraft Alert! Insufficient Balance!\n");
        return;
    }
    users[userIndex].balance -= amount;
    if(users[userIndex].transactionCount < MAX_TRANSACTIONS)
    {
        sprintf(users[userIndex].transactions[users[userIndex].transactionCount++], "Withdrawn %.2f", amount);
    }
    saveAccounts();
    printf("Withdrawal Successful!\n");
    if(users[userIndex].balance < MIN_BALANCE)
    {
        printf("Warning! Minimum Balance Limit Reached!\n");
    }
}

// ---------------- TRANSFER FUNDS ----------------
void transferFunds(int userIndex)
{
    char receiver[13];
    int r;
    float amount;
    printf("Enter Receiver Account Number: ");
    scanf("%12s", receiver);
    r = findAccount(receiver);
    if(r == -1)
    {
        printf("Receiver Account Not Found!\n");
        return;
    }
    if(r == userIndex)
    {
        printf("Cannot Transfer Money to Same Account!\n");
        return;
    }
    printf("Enter Amount to Transfer: ");
    scanf("%f", &amount);
    if(amount <= 0)
    {
        printf("Invalid Transfer Amount!\n");
        return;
    }
    if(amount > users[userIndex].balance)
    {
        printf("Insufficient Balance!\n");
        return;
    }
    users[userIndex].balance -= amount;
    users[r].balance += amount;
    if(users[userIndex].transactionCount < MAX_TRANSACTIONS)
    {
        sprintf(users[userIndex].transactions[users[userIndex].transactionCount++], "Transferred %.2f to %s", amount, receiver);
    }
    if(users[r].transactionCount < MAX_TRANSACTIONS)
    {
        sprintf(users[r].transactions[users[r].transactionCount++], "Received %.2f from %s", amount, users[userIndex].accNo);
    }
    saveAccounts();
    printf("Money Transferred Successfully!\n");
}

// ---------------- TRANSACTION HISTORY ----------------
void transactionHistory(int userIndex)
{
    int i;
    printf("\n========== TRANSACTION HISTORY ==========\n");
    if(users[userIndex].transactionCount == 0)
    {
        printf("No Transactions Available!\n");
        return;
    }
    for(i = 0; i < users[userIndex].transactionCount; i++)
    {
        printf("%d. %s\n",  i + 1,  users[userIndex].transactions[i]);
}  }

// ---------------- ATM SIMULATION ----------------
void atmSimulation(int userIndex)
{
    int choice;
    while(1)
    {
        printf("\n========== ATM SIMULATION ==========\n");
        printf("1. Fast Cash\n2. Mini Statement\n3. Balance Inquiry\n4. Exit ATM\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1:
                if(users[userIndex].balance >= 500)
                {
                    users[userIndex].balance -= 500;
                    if(users[userIndex].transactionCount < MAX_TRANSACTIONS)
                    {
                        sprintf(users[userIndex].transactions[users[userIndex].transactionCount++], "ATM Fast Cash Withdrawn 500.00");
                    }
                    saveAccounts();
                    printf("500 Withdrawn Successfully!\n");
                }
                else
                {
                    printf("Insufficient Balance!\n");
                }
                break;
            case 2:
                transactionHistory(userIndex);
                break;
            case 3:
                checkBalance(userIndex);
                break;
            case 4:
                return;
            default:
                printf("Invalid Choice!\n");
        }
    }
}

// ---------------- LOAN MODULE ----------------
void loanModule(int userIndex)
{
    int choice;
    while(1)
    {
        printf("\n========== LOAN MODULE ==========\n");
        printf("1. Apply Loan\n2. View Loan Amount\n3. Pay EMI\n4. Back\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1:
            {
                float loan;
                printf("Enter Loan Amount: ");
                scanf("%f", &loan);
                if(loan <= 0)
                {
                    printf("Invalid Loan Amount!\n");
                    break;
                }
                users[userIndex].loanAmount += loan;
                users[userIndex].balance += loan;
                if(users[userIndex].transactionCount < MAX_TRANSACTIONS)
                {
                    sprintf(users[userIndex].transactions[users[userIndex].transactionCount++], "Loan Approved %.2f", loan);
                }
                saveAccounts();
                printf("Loan Approved Successfully!\n");
                break;
            }

            case 2:
                printf("Current Loan Amount : %.2f\n", users[userIndex].loanAmount);
                break;
            case 3:
            {
                float emi;
                if(users[userIndex].loanAmount <= 0)
                {   printf("No Outstanding Loan!\n");
                    break;
                }
                printf("Enter EMI Amount: ");
                scanf("%f", &emi);
                if(emi <= 0)
                {   printf("Invalid EMI Amount!\n");
                    break;
                }
                if(emi > users[userIndex].balance)
                {   printf("Insufficient Balance!\n");
                    break;
                }
                if(emi > users[userIndex].loanAmount)
                {   printf("EMI cannot exceed outstanding loan!\n");
                    break;
                }
                users[userIndex].balance -= emi;
                users[userIndex].loanAmount -= emi;
                if(users[userIndex].transactionCount < MAX_TRANSACTIONS)
                {
                    sprintf(users[userIndex].transactions[users[userIndex].transactionCount++], "EMI Paid %.2f", emi);
                }
                saveAccounts();
                printf("EMI Paid Successfully!\n");
                break;
            }
            case 4:
                return;
            default:
                printf("Invalid Choice!\n");
        }
    }
}

// ---------------- VIEW PROFILE ----------------
void viewProfile(int userIndex)
{
    printf("\n========== PROFILE ==========\n");
    printf("Customer Name : %s\n",  users[userIndex].name);
    printf("Account Number: %s\n", users[userIndex].accNo);
    printf("Account Type  : %s\n", users[userIndex].accountType);
    printf("Phone Number  : %s\n", users[userIndex].phone);
    printf("Address       : %s\n", users[userIndex].address);
    printf("Balance       : %.2f\n", users[userIndex].balance);
    printf("Loan Amount   : %.2f\n", users[userIndex].loanAmount);
}
