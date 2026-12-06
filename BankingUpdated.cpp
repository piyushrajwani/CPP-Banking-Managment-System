#include <iostream>
#include <string>
#include <fstream>
using namespace std;

struct Account
{
    string cname;
    double camt;
    long long ano;
};
Account accounts[100];
int accountCount = 0;
double tamt = 0;
long long rano;
bool accountCreated = false;
void loadAccounts()
{
    ifstream file("accounts.txt");
    if(!file.is_open())
    {
        return;
    }
    while(accountCount < 100 &&
          file >> accounts[accountCount].ano)
    {
        file.ignore();
        getline(file, accounts[accountCount].cname);
        file >> accounts[accountCount].camt;
        accountCount++;
    }
    file.close();
    if(accountCount > 0)
    {
        accountCreated = true;
    }
}
void saveAccounts()
{
    ofstream file("accounts.txt");
    if(!file.is_open())
    {
        cout << "\nError saving account information!\n";
        return;
    }
    for(int i = 0; i < accountCount; i++)
    {
        file << accounts[i].ano << endl;
        file << accounts[i].cname << endl;
        file << accounts[i].camt << endl;
    }
    file.close();
}
bool accountExists(long long searchNo)
{
    for(int i = 0; i < accountCount; i++)
    {
        if(accounts[i].ano == searchNo)
        {
            return true;
        }
    }
    return false;
}
void displayAccount()
{
    long long searchNo;
    cout << "\nEnter account number: ";
    cin >> searchNo;
    bool found = false;
    for(int i = 0; i < accountCount; i++)
    {
        if(accounts[i].ano == searchNo)
        {
            cout << "\n========== ACCOUNT DETAILS ==========\n";
            cout << "Account Number : "
                 << accounts[i].ano << endl;
            cout << "Customer Name  : "
                 << accounts[i].cname << endl;
            cout << "Balance        : "
                 << accounts[i].camt << endl;
            cout << "=====================================\n";

            found = true;
            break;
        }
    }
    if(!found)
    {
        cout << "\nAccount not found!\n";
    }
}
void displayAllAccounts()
{
    if(accountCount == 0)
    {
        cout << "\nNo accounts available!\n";
        return;
    }
    cout << "\n\n========== ALL ACCOUNTS ==========\n";
    for(int i = 0; i < accountCount; i++)
    {
        cout << "\nAccount " << i + 1 << endl;
        cout << "---------------------------------\n";
        cout << "Account Number : " << accounts[i].ano << endl;
        cout << "Customer Name  : " << accounts[i].cname << endl;
        cout << "Balance        : " << accounts[i].camt << endl;
    }
    cout << "=================================\n";
}
void deleteAccount()
{
    long long searchNo;
    bool found = false;

    cout << "\nEnter account number to delete: ";
    cin >> searchNo;

    for(int i = 0; i < accountCount; i++)
    {
        if(accounts[i].ano == searchNo)
        {
            for(int j = i; j < accountCount - 1; j++)
            {
                accounts[j] = accounts[j + 1];
            }

            accountCount--;

            saveAccounts();

            cout << "\nACCOUNT DELETED SUCCESSFULLY!\n";

            found = true;
            break;
        }
    }

    if(!found)
    {
        cout << "\nAccount not found!\n";
    }
}
int main()
{
    int n;
    loadAccounts();

    while(true)
    {
        cout << "\n\n========== BANKING MANAGEMENT SYSTEM ==========\n";

        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Transfer Money";
        cout << "\n5. Check Balance";
        cout << "\n6. Display All Accounts";
        cout << "\n7. Delete Account";
        cout << "\n8. Exit";
        cout << "\n\nEnter your choice: ";
        cin >> n;
        if(n == 1)
        {
            if(accountCount >= 100)
            {
                cout << "\nAccount storage is full!\n";
            }
            else
            {
                cout << "\nEnter customer name: ";
                cin.ignore();
                getline(cin, accounts[accountCount].cname);
                cout << "Enter initial amount to be deposited: ";
                cin >> accounts[accountCount].camt;
                if(accounts[accountCount].camt < 0)
                {
                    cout << "\nInvalid amount!\n";
                }
                else
                {
                    cout << "Enter account number: ";
                    cin >> accounts[accountCount].ano;

                    if(accountExists(accounts[accountCount].ano))
                    {
                        cout << "\nAccount number already exists!\n";
                    }
                    else
                    {
                        accountCount++;
                        accountCreated = true;
                        saveAccounts();
                        cout << "\nACCOUNT CREATED SUCCESSFULLY!\n";
                        cout << "\nAccount Number : "
                             << accounts[accountCount - 1].ano << endl;
                        cout << "Customer Name  : "
                             << accounts[accountCount - 1].cname << endl;
                        cout << "Balance        : "
                             << accounts[accountCount - 1].camt << endl;
                    }
                }
            }
        }
        else if(n == 2)
        {
            if(!accountCreated)
            {
                cout << "\nPlease create an account first.\n";
            }
            else
            {
                long long searchNo;
                double damt;
                bool found = false;

                cout << "\nEnter account number: ";
                cin >> searchNo;

                for(int i = 0; i < accountCount; i++)
                {
                    if(accounts[i].ano == searchNo)
                    {
                        cout << "Enter amount to be deposited: ";
                        cin >> damt;

                        if(damt <= 0)
                        {
                            cout << "\nInvalid amount!\n";
                        }
                        else
                        {
                            accounts[i].camt =
                                accounts[i].camt + damt;
                            saveAccounts();
                            cout << "\nAMOUNT DEPOSITED SUCCESSFULLY!\n";

                            cout << "Updated Balance : "
                                 << accounts[i].camt << endl;
                        }

                        found = true;
                        break;
                    }
                }
                if(!found)
                {
                    cout << "\nAccount not found!\n";
                }
            }
        }
        else if(n == 3)
        {
            if(!accountCreated)
            {
                cout << "\nPlease create an account first.\n";
            }
            else
            {
                long long searchNo;
                double wamt;
                bool found = false;

                cout << "\nEnter account number: ";
                cin >> searchNo;

                for(int i = 0; i < accountCount; i++)
                {
                    if(accounts[i].ano == searchNo)
                    {
                        cout << "Enter amount to withdraw: ";
                        cin >> wamt;

                        if(wamt <= 0)
                        {
                            cout << "\nInvalid amount!\n";
                        }
                        else if(wamt <= accounts[i].camt)
                        {
                            accounts[i].camt =
                                accounts[i].camt - wamt;

                            saveAccounts();

                            cout << "\nAMOUNT WITHDRAWN SUCCESSFULLY!\n";

                            cout << "Updated Balance : "
                                 << accounts[i].camt << endl;
                        }
                        else
                        {
                            cout << "\nInsufficient Balance!\n";
                        }

                        found = true;
                        break;
                    }
                }
                if(!found)
                {
                    cout << "\nAccount not found!\n";
                }
            }
        }
        else if(n == 4)
        {
            if(!accountCreated)
            {
                cout << "\nPlease create an account first.\n";
            }
            else
            {
                long long senderNo;
                int senderIndex = -1;
                int receiverIndex = -1;
                cout << "\nEnter sender's account number: ";
                cin >> senderNo;
                cout << "Enter receiver's account number: ";
                cin >> rano;
                cout << "Enter amount to transfer: ";
                cin >> tamt;
                for(int i = 0; i < accountCount; i++)
                {
                    if(accounts[i].ano == senderNo)
                    {
                        senderIndex = i;
                    }

                    if(accounts[i].ano == rano)
                    {
                        receiverIndex = i;
                    }
                }
                if(senderIndex == -1)
                {
                    cout << "\nSender account not found!\n";
                }

                else if(receiverIndex == -1)
                {
                    cout << "\nReceiver account not found!\n";
                }
                else if(senderNo == rano)
                {
                    cout << "\nSender and receiver cannot be same!\n";
                }
                else if(tamt <= 0)
                {
                    cout << "\nInvalid amount! Please enter a valid amount.\n";
                }
                else if(tamt > accounts[senderIndex].camt)
                {
                    cout << "\nInsufficient Balance!\n";
                }
                else
                {
                    accounts[senderIndex].camt =
                        accounts[senderIndex].camt - tamt;
                    accounts[receiverIndex].camt =
                        accounts[receiverIndex].camt + tamt;
                    saveAccounts();
                    cout << "\nAMOUNT TRANSFERRED SUCCESSFULLY!\n";
                    cout << "Transferred Amount : "
                         << tamt << endl;
                    cout << "Receiver's Account Number : "
                         << rano << endl;
                    cout << "Remaining Balance : "
                         << accounts[senderIndex].camt << endl;
                }
            }
        }
        else if(n == 5)
        {
            if(!accountCreated)
            {
                cout << "\nPlease create an account first.\n";
            }
            else
            {
                displayAccount();
            }
        }
        else if(n == 6)
        {
            if(!accountCreated)
            {
                cout << "\nPlease create an account first.\n";
            }
            else
            {
                displayAllAccounts();
            }
        }
        else if(n == 7)
        {
            if(!accountCreated)
            {
                cout << "\nPlease create an account first.\n";
            }
            else
            {
                deleteAccount();
            }
        }
        else if(n == 8)
        {
            cout << "\nThank you for using Banking Management System!\n";
            break;
        }
        else
        {
            cout << "\nInvalid choice! Please try again.\n";
        }
    }

    return 0;
}