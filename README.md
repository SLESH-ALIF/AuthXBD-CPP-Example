# AuthXBD CPP Client

This is a C++ client library for AuthXBD authentication system, compatible with KeyAuth format.

## Features

- **Full KeyAuth Compatibility**: Same API structure and function names
- **AuthXBD Integration**: Connects to your AuthXBD dashboard
- **HWID Binding**: Hardware ID-based device authentication
- **License Validation**: Secure license key verification
- **Session Management**: Encrypted session handling
- **2FA Support**: Two-factor authentication
- **Activity Logging**: Comprehensive logging system

## Setup

### 1. Configuration

Update the configuration in `main.cpp`:

```cpp
// AuthXBD Configuration - Replace with your actual AuthXBD app details
// Get these from your AuthXBD dashboard at https://authxbd.top/
std::string name = skCrypt("your_app_name").decrypt(); // Your AuthXBD application name
std::string ownerid = skCrypt("your_owner_id").decrypt(); // Your AuthXBD owner ID (10 characters)
std::string version = skCrypt("1.0").decrypt(); // Application version
std::string url = skCrypt("https://authxbd.top/api/").decrypt(); // AuthXBD API URL
std::string path = skCrypt("").decrypt(); // Optional path
```

### 2. Dependencies

Required libraries:
- `wininet.lib` (Windows Internet API)
- `json.hpp` (JSON parsing)

### 3. Compilation

```bash
g++ -o authxbd_client main.cpp -lwininet
```

## Usage

### Basic Authentication

```cpp
#include "auth.hpp"

using namespace KeyAuth;

// Initialize the API
api KeyAuthApp(name, ownerid, version, url, path);

int main() {
    // Initialize connection
    KeyAuthApp.init();
    if (!KeyAuthApp.response.success) {
        std::cout << "Failed to initialize: " << KeyAuthApp.response.message << std::endl;
        return 1;
    }

    // Login with username/password
    KeyAuthApp.login("username", "password");
    if (KeyAuthApp.response.success) {
        std::cout << "Login successful!" << std::endl;
        std::cout << "Username: " << KeyAuthApp.user_data.username << std::endl;
        std::cout << "HWID: " << KeyAuthApp.user_data.hwid << std::endl;
    } else {
        std::cout << "Login failed: " << KeyAuthApp.response.message << std::endl;
    }

    return 0;
}
```

### License Key Authentication

```cpp
// Validate license key
KeyAuthApp.license("your_license_key");
if (KeyAuthApp.response.success) {
    std::cout << "License valid!" << std::endl;
} else {
    std::cout << "Invalid license: " << KeyAuthApp.response.message << std::endl;
}
```

### Registration

```cpp
// Register new user with license key
KeyAuthApp.regstr("new_username", "password", "license_key", "email@example.com");
if (KeyAuthApp.response.success) {
    std::cout << "Registration successful!" << std::endl;
} else {
    std::cout << "Registration failed: " << KeyAuthApp.response.message << std::endl;
}
```

## API Functions

### Core Functions
- `init()` - Initialize connection to AuthXBD
- `login(username, password)` - Authenticate user
- `license(key)` - Validate license key
- `regstr(username, password, key, email)` - Register new user
- `check()` - Validate session

### Security Functions
- `ban(reason)` - Log ban request
- `log(message)` - Log activity
- `checkblack()` - Check HWID blacklist
- `enable2fa(code)` - Enable 2FA
- `disable2fa(code)` - Disable 2FA

### Utility Functions
- `var(varid)` - Get variable
- `setvar(var, data)` - Set variable
- `getvar(var)` - Get variable value
- `webhook(id, params, body, contenttype)` - Send webhook
- `download(fileid)` - Download file

## Error Handling

All functions return responses through the `response` object:

```cpp
if (KeyAuthApp.response.success) {
    // Success
    std::cout << KeyAuthApp.response.message << std::endl;
} else {
    // Error
    std::cout << "Error: " << KeyAuthApp.response.message << std::endl;
}
```

## Session Management

The client automatically handles session files (`authxbd_session.json`) for persistent authentication.

## Security Features

- **HWID Binding**: Each device is tied to a unique hardware ID
- **Session Encryption**: All communications are encrypted
- **Blacklist Support**: HWID-based blacklisting
- **Activity Logging**: Comprehensive audit trail
- **2FA Support**: Two-factor authentication

## Integration with AuthXBD Dashboard

1. **Create Application**: Set up your application in the AuthXBD dashboard
2. **Generate Licenses**: Create license keys for your users
3. **Manage Users**: Monitor user activity and manage accounts
4. **View Logs**: Track authentication attempts and system usage

## Support

For support and documentation, visit: https://authxbd.top/

## License

This client is provided as-is for use with AuthXBD authentication system. 