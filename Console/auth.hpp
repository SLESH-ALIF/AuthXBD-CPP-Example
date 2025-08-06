#include <Windows.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <wininet.h>
#include <thread>
#include "json.hpp"
#include <random>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <chrono>
#include <string>
#include <wininet.h>
#include <iostream>
#include <random>
#include <algorithm>
#include <sstream>
#include <chrono>
#include <windows.h>
#include <intrin.h>
#include <iphlpapi.h>
#include <winreg.h>
#include <shlobj.h>
#include <winerror.h>

#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "iphlpapi.lib")

struct channel_struct
{
	std::string author;
	std::string message;
	std::string timestamp;
};

namespace AuthXBD {
	class api {
	public:

		std::string name, ownerid, version, url, path;
		static bool debug;

		api(std::string name, std::string ownerid, std::string version, std::string url, std::string path, bool debugParameter = false)
			: name(name), ownerid(ownerid), version(version), url(url), path(path)
		{
			setDebug(debugParameter);
		}

		void ban(std::string reason = "");
		void init();
		void check(bool check_paid = false);
		void log(std::string msg);
		void license(std::string key, std::string code = "");
		std::string var(std::string varid);
		std::string webhook(std::string id, std::string params, std::string body = "", std::string contenttype = "");
		void setvar(std::string var, std::string vardata);
		std::string getvar(std::string var);
		bool checkblack();
		void web_login();
		void button(std::string value);
		void upgrade(std::string username, std::string key);
		void login(std::string username, std::string password, std::string code = "");
		std::vector<unsigned char> download(std::string fileid);
		void regstr(std::string username, std::string password, std::string key, std::string email = "");
		void chatget(std::string channel);
		bool chatsend(std::string message, std::string channel);
		void changeUsername(std::string newusername);
		std::string fetchonline();
		void fetchstats();
		void forgot(std::string username, std::string email);
		void logout();
		void updateHWID(std::string username, std::string password, std::string code = "");

		class Tfa {
		public:
			std::string secret;
			std::string link;
			Tfa& handleInput(AuthXBD::api& apiInstance);
		private:
			void QrCode();
		};

		Tfa& enable2fa(std::string code = "");
		Tfa& disable2fa(std::string code = "");

		class subscriptions_class {
		public:
			std::string name;
			std::string expiry;
		};

		class userdata {
		public:

			// user data
			std::string username;
			std::string ip;
			std::string hwid;
			std::string createdate;
			std::string lastlogin;

			std::vector<subscriptions_class> subscriptions;
		};

		class appdata {
		public:
			// app data
			std::string numUsers;
			std::string numOnlineUsers;
			std::string numKeys;
			std::string version;
			std::string customerPanelLink;
			std::string downloadLink;
		};

		class responsedata {
		public:
			// response data
			std::vector<channel_struct> channeldata;
			bool success{};
			std::string message;
			bool isPaid{};
		};

		bool activate = false;
		std::string cached_hwid; // Cache the HWID to ensure consistency

		userdata user_data;
		appdata app_data;
		responsedata response;
		Tfa tfa;

	private:
		std::string sessionid, enckey;
		static void setDebug(bool value);
		std::string request(std::string data, std::string url);
		std::string encrypt(std::string message);
		std::string decrypt(std::string message);
		std::string xor_(std::string value, std::string key);
		std::string getRandomString(int len);
		std::string getTimestamp();
	
	public:
		std::string hwid();
	};

	bool api::debug = false;

	void api::setDebug(bool value) {
		debug = value;
	}

	std::string api::getRandomString(int len) {
		std::string str = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
		std::random_device rd;
		std::mt19937 generator(rd());
		std::shuffle(str.begin(), str.end(), generator);
		return str.substr(0, len);
	}

	std::string api::getTimestamp() {
		auto now = std::chrono::system_clock::now();
		auto now_c = std::chrono::system_clock::to_time_t(now);
		std::stringstream ss;
		ss << now_c;
		return ss.str();
	}

		std::string api::hwid() {
		// Try to load cached HWID from registry first
		HKEY hKey;
		char cachedHwid[256] = { 0 };
		if (RegOpenKeyExA(HKEY_CURRENT_USER, "SOFTWARE\\AuthXBD", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
			DWORD hwidSize = sizeof(cachedHwid);
			if (RegQueryValueExA(hKey, "CachedHWID", NULL, NULL, (LPBYTE)cachedHwid, &hwidSize) == ERROR_SUCCESS) {
				RegCloseKey(hKey);
				cached_hwid = std::string(cachedHwid);
				return cached_hwid;
			}
			RegCloseKey(hKey);
		}
		
		// Generate HWID using ONLY completely stable components
		try {
			std::string hwid_components;
			
			// 1. Machine GUID (persists across reinstalls - MOST RELIABLE)
			char machineGuid[256] = { 0 };
			if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Cryptography", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
				DWORD guidSize = sizeof(machineGuid);
				if (RegQueryValueExA(hKey, "MachineGuid", NULL, NULL, (LPBYTE)machineGuid, &guidSize) == ERROR_SUCCESS) {
					hwid_components += std::string(machineGuid);
				}
				RegCloseKey(hKey);
			}
			
			// 2. CPU Vendor (hardware-based, never changes)
			int cpuInfo[4] = { 0 };
			__cpuid(cpuInfo, 0);
			char cpuVendor[13] = { 0 };
			memcpy(cpuVendor, &cpuInfo[1], 4);
			memcpy(cpuVendor + 4, &cpuInfo[3], 4);
			memcpy(cpuVendor + 8, &cpuInfo[2], 4);
			hwid_components += std::string(cpuVendor);
			
			// 3. CPU Family (hardware-based, never changes)
			__cpuid(cpuInfo, 1);
			unsigned int cpuFamily = (cpuInfo[1] >> 16) & 0xFFF;
			hwid_components += std::to_string(cpuFamily);
			
			// 4. Disk Serial Number (hardware-based, never changes)
			DWORD serialNumber = 0;
			if (GetVolumeInformationA("C:\\", NULL, 0, &serialNumber, NULL, NULL, NULL, 0)) {
				hwid_components += std::to_string(serialNumber);
			}
			
			// Create deterministic hash from ONLY stable components
			unsigned int hash = 0;
			for (char c : hwid_components) {
				hash = ((hash << 5) + hash) + c;
			}
			
			// Convert to 16-character hex string
			char hwid[17];
			sprintf_s(hwid, sizeof(hwid), "%08X%08X", hash, (unsigned int)(hash >> 32));
			
			// Cache the HWID in memory and registry for persistence
			cached_hwid = std::string(hwid);
			
			// Save to registry for persistence across application restarts
			if (RegCreateKeyExA(HKEY_CURRENT_USER, "SOFTWARE\\AuthXBD", 0, NULL, REG_OPTION_NON_VOLATILE, KEY_WRITE, NULL, &hKey, NULL) == ERROR_SUCCESS) {
				RegSetValueExA(hKey, "CachedHWID", 0, REG_SZ, (const BYTE*)hwid, strlen(hwid) + 1);
				RegCloseKey(hKey);
			}
			
			return cached_hwid;
		}
		catch (...) {
			// Simple fallback: Machine GUID only (most reliable)
			try {
				HKEY hKey;
				char machineGuid[256] = { 0 };
				if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Cryptography", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
					DWORD guidSize = sizeof(machineGuid);
					if (RegQueryValueExA(hKey, "MachineGuid", NULL, NULL, (LPBYTE)machineGuid, &guidSize) == ERROR_SUCCESS) {
						RegCloseKey(hKey);

						// Use Machine GUID as fallback HWID
						unsigned int hash = 0;
						for (char c : std::string(machineGuid)) {
							hash = ((hash << 5) + hash) + c;
						}

						char hwid[17];
						sprintf_s(hwid, sizeof(hwid), "%08X%08X", hash, (unsigned int)(hash >> 32));
						return std::string(hwid);
					}
					RegCloseKey(hKey);
				}
			}
			catch (...) {
				// Ultimate fallback: Fixed constant
				std::string fallback = "FALLBACK_HWID_CONSTANT";
				unsigned int hash = 0;
				for (char c : fallback) {
					hash = ((hash << 5) + hash) + c;
				}

				char hwid[17];
				sprintf_s(hwid, sizeof(hwid), "%08X%08X", hash, (unsigned int)(hash >> 32));
				return std::string(hwid);
			}
		}

		return "UNKNOWN_HWID";
	}

	std::string api::xor_(std::string value, std::string key) {
		std::string retval(value);
		long long index = 0;
		for (int i = 0; i < value.size(); i++) {
			retval[i] = value[i] ^ key[index];
			index++;
			if (index >= key.size()) index = 0;
		}
		return retval;
	}

	std::string api::encrypt(std::string message) {
		return xor_(message, enckey);
	}

	std::string api::decrypt(std::string message) {
		return xor_(message, enckey);
	}

	std::string api::request(std::string data, std::string url) {
		HINTERNET hInternet = InternetOpenA("Mozilla/5.0", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
		if (!hInternet) return "";

		HINTERNET hConnect = InternetConnectA(hInternet, "authxbd.top", INTERNET_DEFAULT_HTTPS_PORT, NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
		if (!hConnect) {
			InternetCloseHandle(hInternet);
			return "";
		}

		HINTERNET hRequest = HttpOpenRequestA(hConnect, "POST", "/api/authxbd", NULL, NULL, NULL, INTERNET_FLAG_SECURE, 0);
		if (!hRequest) {
			InternetCloseHandle(hConnect);
			InternetCloseHandle(hInternet);
			return "";
		}

		std::string headers = "Content-Type: application/x-www-form-urlencoded\r\n";
		HttpAddRequestHeadersA(hRequest, headers.c_str(), headers.length(), HTTP_ADDREQ_FLAG_ADD);

		BOOL bResult = HttpSendRequestA(hRequest, NULL, 0, (LPVOID)data.c_str(), data.length());
		if (!bResult) {
			InternetCloseHandle(hRequest);
			InternetCloseHandle(hConnect);
			InternetCloseHandle(hInternet);
			return "";
		}

		std::string response;
		char buffer[1024];
		DWORD bytesRead;
		while (InternetReadFile(hRequest, buffer, sizeof(buffer) - 1, &bytesRead) && bytesRead > 0) {
			buffer[bytesRead] = 0;
			response += buffer;
		}

		InternetCloseHandle(hRequest);
		InternetCloseHandle(hConnect);
		InternetCloseHandle(hInternet);

		return response;
	}

	void api::init() {
		// Initialize session and encryption key
		enckey = getRandomString(16);
		sessionid = getRandomString(16);

		// Validate required fields
		if (name.empty()) {
			response.success = false;
			response.message = "Application name is required";
			return;
		}

		if (ownerid.empty()) {
			response.success = false;
			response.message = "Owner ID is required";
			return;
		}

		if (version.empty()) {
			response.success = false;
			response.message = "Application version is required";
			return;
		}

		if (url.empty()) {
			response.success = false;
			response.message = "API URL is required";
			return;
		}

		// Generate HWID for validation
		std::string hwid_value = hwid();
		if (hwid_value.empty()) {
			response.success = false;
			response.message = "Failed to generate hardware ID";
			return;
		}

		// Attempt to connect to AuthXBD servers
		std::string data = "type=init&ver=" + version + "&name=" + name + "&ownerid=" + ownerid + "&sessionid=" + sessionid + "&hwid=" + hwid_value;
		response.message = request(data, url);

		if (response.message.empty()) {
			response.success = false;
			response.message = "Failed to connect to AuthXBD servers. Check your internet connection.";
			return;
		}

		try {
			auto json = nlohmann::json::parse(response.message);
			response.success = json["success"];
			response.message = json["message"];

			if (response.success) {
				// Update session and encryption key from server response
				if (json.contains("sessionid")) {
					sessionid = json["sessionid"];
				}
				if (json.contains("enckey")) {
					enckey = json["enckey"];
				}

				// Store application data if provided
				if (json.contains("app")) {
					auto app = json["app"];
					if (app.contains("numUsers")) app_data.numUsers = app["numUsers"];
					if (app.contains("numOnlineUsers")) app_data.numOnlineUsers = app["numOnlineUsers"];
					if (app.contains("numKeys")) app_data.numKeys = app["numKeys"];
					if (app.contains("version")) app_data.version = app["version"];
					if (app.contains("customerPanelLink")) app_data.customerPanelLink = app["customerPanelLink"];
					if (app.contains("downloadLink")) app_data.downloadLink = app["downloadLink"];
				}
			}
			else {
				// Handle specific error cases
				if (response.message.find("Application not found") != std::string::npos) {
					response.message = "Application not found. Please check your application name and owner ID.";
				}
				else if (response.message.find("Invalid owner ID") != std::string::npos) {
					response.message = "Invalid owner ID. Please check your configuration.";
				}
				else if (response.message.find("Version mismatch") != std::string::npos) {
					response.message = "Application version mismatch. Please update your application.";
				}
				else if (response.message.find("Application disabled") != std::string::npos) {
					response.message = "Application is currently disabled. Please contact support.";
				}
			}
		}
		catch (const std::exception& e) {
			response.success = false;
			response.message = "Invalid response from AuthXBD servers: " + std::string(e.what());
		}
		catch (...) {
			response.success = false;
			response.message = "Invalid response from AuthXBD servers";
		}
	}

	void api::login(std::string username, std::string password, std::string code) {
		std::string data = "type=login&username=" + username + "&password=" + password + "&hwid=" + hwid() + "&name=" + name;
		if (!code.empty()) data += "&code=" + code;

		response.message = request(data, url + "authxbd");
		if (response.message.empty()) {
			response.success = false;
			response.message = "Failed to connect to AuthXBD servers";
			return;
		}

		try {
			auto json = nlohmann::json::parse(response.message);
			response.success = json["success"];
			response.message = json["message"];
			if (response.success) {
				user_data.username = json["user"]["username"];
				user_data.ip = json["user"]["ip"];
				user_data.hwid = json["user"]["hwid"];
				user_data.createdate = json["user"]["createdate"];
				user_data.lastlogin = json["user"]["lastlogin"];
				response.isPaid = json["user"]["isPaid"];
			}
		}
		catch (...) {
			response.success = false;
			response.message = "Invalid response from AuthXBD servers";
		}
	}

	void api::regstr(std::string username, std::string password, std::string key, std::string email) {
		std::string data = "type=register&username=" + username + "&password=" + password + "&key=" + key + "&hwid=" + hwid() + "&name=" + name;
		if (!email.empty()) data += "&email=" + email;

		response.message = request(data, url + "authxbd");
		if (response.message.empty()) {
			response.success = false;
			response.message = "Failed to connect to AuthXBD servers";
			return;
		}

		try {
			auto json = nlohmann::json::parse(response.message);
			response.success = json["success"];
			response.message = json["message"];
		}
		catch (...) {
			response.success = false;
			response.message = "Invalid response from AuthXBD servers";
		}
	}

	void api::license(std::string key, std::string code) {
		std::string data = "type=license&key=" + key + "&hwid=" + hwid() + "&name=" + name;
		if (!code.empty()) data += "&code=" + code;

		response.message = request(data, url + "authxbd");
		if (response.message.empty()) {
			response.success = false;
			response.message = "Failed to connect to AuthXBD servers";
			return;
		}

		try {
			auto json = nlohmann::json::parse(response.message);
			response.success = json["success"];
			response.message = json["message"];
			if (response.success) {
				user_data.username = json["user"]["username"];
				user_data.ip = json["user"]["ip"];
				user_data.hwid = json["user"]["hwid"];
				user_data.createdate = json["user"]["createdate"];
				user_data.lastlogin = json["user"]["lastlogin"];
				response.isPaid = json["user"]["isPaid"];
			}
		}
		catch (...) {
			response.success = false;
			response.message = "Invalid response from AuthXBD servers";
		}
	}

	void api::check(bool check_paid) {
		std::string data = "type=check";
		if (check_paid) data += "&check_paid=true";

		response.message = request(data, url + "authxbd");
		if (response.message.empty()) {
			response.success = false;
			response.message = "Failed to connect to AuthXBD servers";
			return;
		}

		try {
			auto json = nlohmann::json::parse(response.message);
			response.success = json["success"];
			response.message = json["message"];
			response.isPaid = json["isPaid"];
		}
		catch (...) {
			response.success = false;
			response.message = "Invalid response from AuthXBD servers";
		}
	}

	void api::ban(std::string reason) {
		std::string data = "type=ban&reason=" + reason + "&sessionid=" + sessionid;
		response.message = request(data, url);
	}

	void api::log(std::string msg) {
		std::string data = "type=log&message=" + msg + "&sessionid=" + sessionid;
		request(data, url);
	}

	std::string api::var(std::string varid) {
		std::string data = "type=var&varid=" + varid + "&sessionid=" + sessionid;
		return request(data, url);
	}

	std::string api::webhook(std::string id, std::string params, std::string body, std::string contenttype) {
		std::string data = "type=webhook&id=" + id + "&params=" + params + "&body=" + body + "&contenttype=" + contenttype + "&sessionid=" + sessionid;
		return request(data, url);
	}

	void api::setvar(std::string var, std::string vardata) {
		std::string data = "type=setvar&var=" + var + "&data=" + vardata + "&sessionid=" + sessionid;
		response.message = request(data, url);
	}

	std::string api::getvar(std::string var) {
		std::string data = "type=getvar&var=" + var + "&sessionid=" + sessionid;
		return request(data, url);
	}

	bool api::checkblack() {
		std::string data = "type=checkblack&hwid=" + hwid() + "&sessionid=" + sessionid;
		response.message = request(data, url);
		try {
			auto json = nlohmann::json::parse(response.message);
			return json["blacklisted"];
		}
		catch (...) {
			return false;
		}
	}

	void api::web_login() {
		std::string data = "type=weblogin&sessionid=" + sessionid;
		response.message = request(data, url);
	}

	void api::button(std::string value) {
		std::string data = "type=button&value=" + value + "&sessionid=" + sessionid;
		response.message = request(data, url);
	}

	void api::upgrade(std::string username, std::string key) {
		std::string data = "type=upgrade&username=" + username + "&key=" + key + "&sessionid=" + sessionid;
		response.message = request(data, url);
	}

	std::vector<unsigned char> api::download(std::string fileid) {
		std::string data = "type=file&fileid=" + fileid + "&sessionid=" + sessionid;
		std::string response = request(data, url);
		return std::vector<unsigned char>(response.begin(), response.end());
	}

	void api::chatget(std::string channel) {
		std::string data = "type=chatget&channel=" + channel + "&sessionid=" + sessionid;
		response.message = request(data, url);
	}

	bool api::chatsend(std::string message, std::string channel) {
		std::string data = "type=chatsend&message=" + message + "&channel=" + channel + "&sessionid=" + sessionid;
		response.message = request(data, url);
		try {
			auto json = nlohmann::json::parse(response.message);
			return json["success"];
		}
		catch (...) {
			return false;
		}
	}

	void api::changeUsername(std::string newusername) {
		std::string data = "type=changeusername&newusername=" + newusername + "&sessionid=" + sessionid;
		response.message = request(data, url);
	}

	std::string api::fetchonline() {
		std::string data = "type=fetchonline&sessionid=" + sessionid;
		return request(data, url);
	}

	void api::fetchstats() {
		std::string data = "type=fetchstats&sessionid=" + sessionid;
		response.message = request(data, url);
	}

	void api::forgot(std::string username, std::string email) {
		std::string data = "type=forgot&username=" + username + "&email=" + email + "&sessionid=" + sessionid;
		response.message = request(data, url);
	}

	void api::logout() {
		std::string data = "type=logout&sessionid=" + sessionid;
		request(data, url);
	}

	void api::updateHWID(std::string username, std::string password, std::string code) {
		std::string data = "type=updatehwid&username=" + username + "&password=" + password + "&hwid=" + hwid() + "&sessionid=" + sessionid + "&name=" + name;
		if (!code.empty()) data += "&code=" + code;

		response.message = request(data, url);
		if (response.message.empty()) {
			response.success = false;
			response.message = "Failed to connect to AuthXBD servers";
			return;
		}

		try {
			auto json = nlohmann::json::parse(response.message);
			response.success = json["success"];
			response.message = json["message"];
		}
		catch (...) {
			response.success = false;
			response.message = "Invalid response from AuthXBD servers";
		}
	}

	AuthXBD::api::Tfa& AuthXBD::api::enable2fa(std::string code) {
		std::string data = "type=enable2fa&code=" + code + "&sessionid=" + sessionid;
		response.message = request(data, url);
		return tfa;
	}

	AuthXBD::api::Tfa& AuthXBD::api::disable2fa(std::string code) {
		std::string data = "type=disable2fa&code=" + code + "&sessionid=" + sessionid;
		response.message = request(data, url);
		return tfa;
	}

	AuthXBD::api::Tfa& AuthXBD::api::Tfa::handleInput(AuthXBD::api& apiInstance) {
		std::string code;
		std::cout << "Enter 2FA code: ";
		std::cin >> code;
		apiInstance.enable2fa(code);
		return *this;
	}

	void AuthXBD::api::Tfa::QrCode() {
		// QR code generation would go here
	}
}
