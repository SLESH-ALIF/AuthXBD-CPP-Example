#include <Windows.h>
#include "auth.hpp"
#include <string>
#include <thread>
#include "utils.hpp"
#include "skStr.h"
#include <iostream>
std::string tm_to_readable_time(tm ctx);
static std::time_t string_to_timet(std::string timestamp);
static std::tm timet_to_tm(time_t timestamp);
const std::string compilation_date = (std::string)skCrypt(__DATE__);
const std::string compilation_time = (std::string)skCrypt(__TIME__);
void sessionStatus();

using namespace AuthXBD;

// AuthXBD Configuration - Replace with your actual AuthXBD app details
// Get these from your AuthXBD dashboard at https://authxbd.top/
std::string name = skCrypt("ganjaman").decrypt(); // Your AuthXBD application name
std::string ownerid = skCrypt("CTuRZnMrAP").decrypt(); // Your AuthXBD owner ID (10 characters)
std::string version = skCrypt("1.0").decrypt(); // Application version
std::string url = skCrypt("https://authxbd.top/api/").decrypt(); // AuthXBD API URL
std::string path = skCrypt("").decrypt(); // Optional path

api AuthXBDApp(name, ownerid, version, url, path);

int main()
{
    std::string consoleTitle = skCrypt("AuthXBD Loader - Built at:  ").decrypt() + compilation_date + " " + compilation_time;
    SetConsoleTitleA(consoleTitle.c_str());

    AuthXBDApp.init();
    if (!AuthXBDApp.response.success)
    {
        std::cout << skCrypt("\n Status: ") << AuthXBDApp.response.message;
        Sleep(1500);
        exit(1);
    }

    std::string username, password, key, TfaCode; // keep this before the auto-login with saved file.
    // because if you don't and the user has 2FA on, then they won't be asked for 2FA code and can't login.

    if (std::filesystem::exists("authxbd_session.json")) // AuthXBD session file
    {
        if (!CheckIfJsonKeyExists("authxbd_session.json", "username"))
        {
            key = ReadFromJson("authxbd_session.json", "license");
            AuthXBDApp.license(key);
        }
        else
        {
            username = ReadFromJson("authxbd_session.json", "username");
            password = ReadFromJson("authxbd_session.json", "password");
            AuthXBDApp.login(username, password);
        }
    }
    else
    {
        std::cout << skCrypt("\n\n AuthXBD Authentication");
        std::cout << skCrypt("\n [1] Login\n [2] Register\n [3] License key only\n [4] Update HWID\n\n Choose option: ");

        int option;

        std::cin >> option;
        switch (option)
        {
        case 1:
            std::cout << skCrypt("\n\n Enter username: ");
            std::cin >> username;
            std::cout << skCrypt("\n Enter password: ");
            std::cin >> password;
            AuthXBDApp.login(username, password, "");
            break;
        case 2:
            std::cout << skCrypt("\n\n Enter username: ");
            std::cin >> username;
            std::cout << skCrypt("\n Enter password: ");
            std::cin >> password;
            std::cout << skCrypt("\n Enter license: ");
            std::cin >> key;
            AuthXBDApp.regstr(username, password, key);
            break;
        case 3:
            std::cout << skCrypt("\n Enter license: ");
            std::cin >> key;
            AuthXBDApp.license(key, "");
            break;
        case 4:
            std::cout << skCrypt("\n\n Enter username: ");
            std::cin >> username;
            std::cout << skCrypt("\n Enter password: ");
            std::cin >> password;
            AuthXBDApp.updateHWID(username, password, "");
            break;
        default:
            std::cout << skCrypt("\n\n Status: Failure: Invalid Selection");
            Sleep(3000);
            exit(1);
        }
    }

    if (AuthXBDApp.response.message.empty()) exit(11);
    if (!AuthXBDApp.response.success)
    {
        if (AuthXBDApp.response.message == "2FA code required.") {
            if (username.empty() || password.empty()) {
                std::cout << skCrypt("\n Your account has 2FA enabled, please enter 6-digit code:");
                std::cin >> TfaCode;
                AuthXBDApp.license(key, TfaCode);
            }
            else {
                std::cout << skCrypt("\n Your account has 2FA enabled, please enter 6-digit code:");
                std::cin >> TfaCode;
                AuthXBDApp.login(username, password, TfaCode);
            }

            if (AuthXBDApp.response.message.empty()) exit(11);
            if (!AuthXBDApp.response.success) {
                std::cout << skCrypt("\n Status: ") << AuthXBDApp.response.message;
                std::remove("authxbd_session.json");
                Sleep(1500);
                exit(1);
            }
        }
        else {
            std::cout << skCrypt("\n Status: ") << AuthXBDApp.response.message;
            std::remove("authxbd_session.json");
            Sleep(1500);
            exit(1);
        }
    }

    if (username.empty() || password.empty())
    {
        WriteToJson("authxbd_session.json", "license", key, false, "", "");
        std::cout << skCrypt("Successfully Created AuthXBD Session File For Auto Login");
    }
    else
    {
        WriteToJson("authxbd_session.json", "username", username, true, "password", password);
        std::cout << skCrypt("Successfully Created AuthXBD Session File For Auto Login");
    }

    /*
    * Do NOT remove this checkAuthenticated() function.
    * It protects you from cracking, it would be NOT be a good idea to remove it
    */
    std::thread run(checkAuthenticated, ownerid);
    // do NOT remove checkAuthenticated(), it MUST stay for security reasons
    std::thread check(sessionStatus); // do NOT remove this function either.

    //enable 2FA 
    // KeyAuthApp.enable2fa(); you will need to ask for the code
    //enable 2fa without the need of asking for the code
    //KeyAuthApp.enable2fa().handleInput(KeyAuthApp);

    //disbale 2FA
    // KeyAuthApp.disable2fa();

    if (AuthXBDApp.user_data.username.empty()) exit(10);
    std::cout << skCrypt("\n AuthXBD User data:");
    std::cout << skCrypt("\n Username: ") << AuthXBDApp.user_data.username;
    std::cout << skCrypt("\n IP address: ") << AuthXBDApp.user_data.ip;
    std::cout << skCrypt("\n Hardware-Id: ") << AuthXBDApp.user_data.hwid;
    std::cout << skCrypt("\n Create date: ") << tm_to_readable_time(timet_to_tm(string_to_timet(AuthXBDApp.user_data.createdate)));
    std::cout << skCrypt("\n Last login: ") << tm_to_readable_time(timet_to_tm(string_to_timet(AuthXBDApp.user_data.lastlogin)));
    std::cout << skCrypt("\n Subscription(s): ");

    for (int i = 0; i < AuthXBDApp.user_data.subscriptions.size(); i++) {
        auto sub = AuthXBDApp.user_data.subscriptions.at(i);
        std::cout << skCrypt("\n name: ") << sub.name;
        std::cout << skCrypt(" : expiry: ") << tm_to_readable_time(timet_to_tm(string_to_timet(sub.expiry)));
    }

    std::cout << skCrypt("\n\n Status: ") << AuthXBDApp.response.message;

    // Your application code goes here
    std::cout << skCrypt("\n\n Welcome to AuthXBD! Your application is now authenticated.");
    std::cout << skCrypt("\n You can now run your protected application code here.");
    
    // Example: Run your protected application
    // YourMainApplicationFunction();

    std::cout << skCrypt("\n\n Closing in five seconds...");
    Sleep(5000);

    return 0;
}

void sessionStatus() {
    AuthXBDApp.check(true); // do NOT specify true usually, it is slower and will get you blocked from API
    if (!AuthXBDApp.response.success) {
        exit(0);
    }

    if (AuthXBDApp.response.isPaid) {
        while (true) {
            Sleep(20000); // this MUST be included or else you get blocked from API
            AuthXBDApp.check();
            if (!AuthXBDApp.response.success) {
                exit(0);
            }
        }
    }
}

std::string tm_to_readable_time(tm ctx) {
    char buffer[80];

    strftime(buffer, sizeof(buffer), "%a %m/%d/%y %H:%M:%S %Z", &ctx);

    return std::string(buffer);
}

static std::time_t string_to_timet(std::string timestamp) {
    auto cv = strtol(timestamp.c_str(), NULL, 10); // long

    return (time_t)cv;
}

static std::tm timet_to_tm(time_t timestamp) {
    std::tm context;

    localtime_s(&context, &timestamp);

    return context;
}
