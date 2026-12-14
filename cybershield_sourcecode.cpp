#include <iostream>
#include <iomanip>
#include <windows.h>
#include <string>
#include <fstream>

using namespace std;

// Global Arrays
string usernames[100];
string activities[100];
string ipAddresses[100];

// Demo IP List (Not verified threat intelligence)
string suspiciousIPs[4] = {
    "192.168.1.100",
    "10.0.0.50",
    "172.16.0.99",
    "203.0.113.25"
};

// Global Counters
int totalActivities = 0;
int successfulLogins = 0;
int failedLogins = 0;
int suspiciousCount = 0;

// Function Prototypes
void header();
void menu();
void loginSystem();
void passwordChecker();
void ipChecker();
void securityReport();
void activityLogs();

void saveActivity(string, string, string);
bool checkIP(string);
void setColor(int);


// Main Function
int main()
{
    SetConsoleTitleA("CyberShield Security System");

    menu();

    return 0;
}


// Console Color Function
void setColor(int color)
{
    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE), color
    );
}


// Header Function
void header()
{
    setColor(11);

    cout << "\n========================================\n";
    cout << "              CYBERSHIELD\n";
    cout << "     SECURITY MONITORING SYSTEM\n";
    cout << "========================================\n";

    setColor(7);
}


// Main Menu
void menu()
{
    int choice;

    do
    {
        system("cls");

        header();

        cout << "\n1. Login Security System";
        cout << "\n2. Password Strength Checker";
        cout << "\n3. Suspicious IP Checker";
        cout << "\n4. Security Threat Report";
        cout << "\n5. View Saved Activity Logs";
        cout << "\n6. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                loginSystem();
                break;

            case 2:
                passwordChecker();
                break;

            case 3:
                ipChecker();
                break;

            case 4:
                securityReport();
                break;

            case 5:
                activityLogs();
                break;

            case 6:
                cout << "\nThank you for using CyberShield!\n";
                break;

            default:
                setColor(12);
                cout << "\nInvalid choice!";
                setColor(7);
                Sleep(1000);
        }

    } while(choice != 6);
}


// Save Activity Function
void saveActivity(string user, string activity, string ip)
{
    // Store Activity In Arrays
    if(totalActivities < 100)
    {
        usernames[totalActivities] = user;
        activities[totalActivities] = activity;
        ipAddresses[totalActivities] = ip;

        totalActivities++;
    }

    // Save Activity Permanently In File
    ofstream file("activity_logs.txt", ios::app);

    if(file.is_open())
    {
        file << "Username: " << user << endl;
        file << "Activity: " << activity << endl;
        file << "IP Address: " << ip << endl;

        file << "----------------------------------------\n";

        file.close();
    }
    else
    {
        setColor(12);
        cout << "\nWarning: Activity could not be saved!\n";
        setColor(7);
    }
}


// Login Security Function
void loginSystem()
{
    string username, password;

    int attempts = 0;
    bool access = false;

    system("cls");
    header();

    cout << "\nLOGIN SECURITY SYSTEM\n";

    while(attempts < 3)
    {
        cout << "\nEnter username: ";
        cin >> username;

        cout << "Enter password: ";
        cin >> password;

        if(username == "admin" && password == "Cyber123!")
        {
            setColor(10);

            cout << "\nAccess Granted!\n";

            setColor(7);

            successfulLogins++;

            saveActivity(username, "Successful Login", "-");

            access = true;
            break;
        }
        else
        {
            setColor(12);

            cout << "\nInvalid Login Credentials!\n";

            setColor(7);

            attempts++;
            failedLogins++;

            saveActivity(username, "Failed Login", "-");

            cout << "Remaining Attempts: "
                 << 3 - attempts << "\n";
        }
    }

    if(access == false)
    {
        setColor(12);

        cout << "\nSecurity Alert: Maximum attempts reached!\n";

        setColor(7);
    }

    system("pause");
}


// Password Strength Checker
void passwordChecker()
{
    string password;

    bool upper = false;
    bool lower = false;
    bool number = false;
    bool special = false;

    int score = 0;

    system("cls");
    header();

    cout << "\nPASSWORD STRENGTH CHECKER\n";

    cout << "\nEnter a sample password: ";
    cin >> password;

    for(int i = 0; i < password.length(); i++)
    {
        if(password[i] >= 'A' && password[i] <= 'Z')
            upper = true;

        else if(password[i] >= 'a' && password[i] <= 'z')
            lower = true;

        else if(password[i] >= '0' && password[i] <= '9')
            number = true;

        else
            special = true;
    }

    if(password.length() >= 8)
        score++;

    if(upper == true)
        score++;

    if(lower == true)
        score++;

    if(number == true)
        score++;

    if(special == true)
        score++;

    cout << "\nPassword Score: " << score << "/5";

    string result;

    if(score <= 2)
    {
        setColor(12);

        cout << "\nPassword Strength: WEAK";

        result = "Password Strength: WEAK";
    }
    else if(score <= 4)
    {
        setColor(14);

        cout << "\nPassword Strength: MEDIUM";

        result = "Password Strength: MEDIUM";
    }
    else
    {
        setColor(10);

        cout << "\nPassword Strength: STRONG";

        result = "Password Strength: STRONG";
    }

    setColor(7);

    // Save Result, NOT The Actual Password
    saveActivity("Password Checker", result, "-");

    system("pause");
}


// Check Suspicious IP Function
bool checkIP(string ip)
{
    for(int i = 0; i < 4; i++)
    {
        if(ip == suspiciousIPs[i])
        {
            return true;
        }
    }

    return false;
}


// IP Checker Function
void ipChecker()
{
    string ip;

    system("cls");
    header();

    cout << "\nSUSPICIOUS IP CHECKER\n";

    cout << "\nEnter IP Address: ";
    cin >> ip;

    if(checkIP(ip))
    {
        setColor(12);

        cout << "\nWARNING! Suspicious IP Match Found!\n";

        setColor(7);

        suspiciousCount++;

        saveActivity("Network", "Suspicious IP Match", ip);
    }
    else
    {
        setColor(10);

        cout << "\nNo Match Found in Suspicious IP List.\n";

        setColor(7);

        saveActivity("Network", "IP Not Flagged", ip);
    }

    system("pause");
}


// View Saved Activity Logs
void activityLogs()
{
    string line;

    system("cls");
    header();

    cout << "\nSAVED SECURITY ACTIVITY LOGS\n\n";

    ifstream file("activity_logs.txt");

    if(!file.is_open())
    {
        cout << "No saved activity records found.\n";
    }
    else
    {
        while(getline(file, line))
        {
            cout << line << endl;
        }

        file.close();
    }

    system("pause");
}


// Security Threat Report
void securityReport()
{
    int threatScore;

    system("cls");
    header();

    cout << "\nSECURITY THREAT REPORT\n\n";

    cout << "Current Session Activities: "
         << totalActivities << endl;

    cout << "Successful Logins: "
         << successfulLogins << endl;

    cout << "Failed Logins: "
         << failedLogins << endl;

    cout << "Suspicious IP Matches: "
         << suspiciousCount << endl;

    threatScore = (failedLogins * 10) +
                  (suspiciousCount * 15);

    if(threatScore > 100)
        threatScore = 100;

    cout << "\nThreat Score: "
         << threatScore << "/100";

    if(threatScore <= 20)
    {
        setColor(10);

        cout << "\nThreat Level: LOW";
    }
    else if(threatScore <= 50)
    {
        setColor(14);

        cout << "\nThreat Level: MEDIUM";
    }
    else
    {
        setColor(12);

        cout << "\nThreat Level: HIGH";
    }

    setColor(7);

    cout << "\n\nNote: This is a simulated security report.";
    cout << "\nStatistics represent the current session only.\n";

    system("pause");
}