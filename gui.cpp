#include "raylib.h"
#include "../include/Bank.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

enum class Screen
{
    MainMenu,
    CreateAccount,
    Login,
    Dashboard,
    Deposit,
    Withdraw,
    Transfer,
    Transactions,
    AccountDetails
};

enum class ActiveField
{
    None,
    CreateAccountNum,
    CreateName,
    CreatePin,
    CreateDeposit,
    LoginAccountNum,
    LoginPin,
    DepositAmount,
    WithdrawAmount,
    TransferRecipient,
    TransferAmount
};

namespace Theme
{
    const Color Bg          = { 10, 10, 15, 255 };
    const Color Panel       = { 24, 27, 36, 255 };
    const Color PanelBorder = { 58, 66, 86, 255 };
    const Color InputBg     = { 16, 18, 25, 255 };
    const Color InputActive = { 70, 130, 220, 255 };
    const Color Button      = { 42, 50, 68, 255 };
    const Color ButtonHover = { 62, 76, 104, 255 };
    const Color Accent      = { 52, 112, 205, 255 };
    const Color Text        = { 235, 238, 245, 255 };
    const Color Muted       = { 160, 168, 184, 255 };
    const Color Success     = { 76, 195, 128, 255 };
    const Color Error       = { 235, 92, 92, 255 };
}

void DrawCenteredText(const char* text, int y, int fontSize, Color color)
{
    int width = MeasureText(text, fontSize);
    DrawText(text, (GetScreenWidth() - width) / 2, y, fontSize, color);
}

bool DrawButton(Rectangle bounds, const char* label, int fontSize = 22, Color baseColor = Theme::Button)
{
    Vector2 mouse = GetMousePosition();
    bool hovered = CheckCollisionPointRec(mouse, bounds);
    bool clicked = hovered && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);

    Color fill = hovered ? Theme::ButtonHover : baseColor;
    DrawRectangleRec(bounds, fill);
    DrawRectangleLinesEx(bounds, 1.5f, hovered ? Theme::InputActive : Theme::PanelBorder);

    int textWidth = MeasureText(label, fontSize);
    int textX = static_cast<int>(bounds.x + (bounds.width - textWidth) / 2.0f);
    int textY = static_cast<int>(bounds.y + (bounds.height - fontSize) / 2.0f);
    DrawText(label, textX, textY, fontSize, Theme::Text);

    return clicked;
}

void UpdateTextBuffer(char* buffer, int maxLen, bool numericOnly, bool allowDecimal)
{
    int len = static_cast<int>(std::strlen(buffer));

    int ch = GetCharPressed();
    while (ch > 0)
    {
        if (len < maxLen - 1)
        {
            bool valid = false;
            if (numericOnly)
            {
                if (ch >= '0' && ch <= '9')
                    valid = true;
                else if (allowDecimal && ch == '.' && std::strchr(buffer, '.') == nullptr)
                    valid = true;
            }
            else if (ch >= 32 && ch <= 126)
            {
                valid = true;
            }

            if (valid)
            {
                buffer[len++] = static_cast<char>(ch);
                buffer[len] = '\0';
            }
        }
        ch = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && len > 0)
    {
        buffer[len - 1] = '\0';
    }
}

void DrawTextInput(
    Rectangle bounds,
    const char* label,
    char* buffer,
    int maxLen,
    ActiveField field,
    ActiveField& activeField,
    bool password = false,
    bool numericOnly = false,
    bool allowDecimal = false
)
{
    DrawText(label, static_cast<int>(bounds.x), static_cast<int>(bounds.y - 26), 20, Theme::Muted);

    Vector2 mouse = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (CheckCollisionPointRec(mouse, bounds))
            activeField = field;
        else if (activeField == field)
            activeField = ActiveField::None;
    }

    bool isFocused = (activeField == field);
    if (isFocused)
        UpdateTextBuffer(buffer, maxLen, numericOnly, allowDecimal);

    DrawRectangleRec(bounds, Theme::InputBg);
    DrawRectangleLinesEx(bounds, isFocused ? 2.0f : 1.5f, isFocused ? Theme::InputActive : Theme::PanelBorder);

    std::string display;
    if (password)
        display.assign(std::strlen(buffer), '*');
    else
        display = buffer;

    if (isFocused && (static_cast<int>(GetTime() * 2.0) % 2 == 0))
        display.push_back('|');

    DrawText(
        display.c_str(),
        static_cast<int>(bounds.x + 14),
        static_cast<int>(bounds.y + (bounds.height - 22) / 2.0f),
        22,
        Theme::Text
    );
}

int ParseIntSafe(const char* buf)
{
    if (buf[0] == '\0') return 0;
    try { return std::stoi(buf); }
    catch (...) { return 0; }
}

double ParseDoubleSafe(const char* buf)
{
    if (buf[0] == '\0') return 0.0;
    try { return std::stod(buf); }
    catch (...) { return 0.0; }
}

int main()
{
    const int screenWidth = 1200;
    const int screenHeight = 750;

    InitWindow(screenWidth, screenHeight, "Account Database made by Aarush Nandi");
    SetTargetFPS(60);

    Bank bank;
    Screen currentScreen = Screen::MainMenu;
    ActiveField activeField = ActiveField::None;
    Account* loggedInAccount = nullptr;

    // Create Account state
    char accountNumBuf[32] = "";
    char name[100] = "";
    char pin[20] = "";
    char initialDepositBuf[32] = "";
    bool accountCreated = false;
    bool accountCreateError = false;
    std::string accountCreateMessage;

    // Login state
    char loginAccountNumBuf[32] = "";
    char loginPin[20] = "";
    bool loginError = false;
    std::string loginErrorMessage;

    // Deposit state
    char depositBuf[32] = "";
    bool depositMessage = false;
    bool depositIsError = false;
    std::string depositStatus;

    // Withdraw state
    char withdrawBuf[32] = "";
    bool withdrawMessage = false;
    bool withdrawIsError = false;
    std::string withdrawStatus;

    // Transfer state
    char recipientBuf[32] = "";
    char transferAmountBuf[32] = "";
    bool transferMessage = false;
    bool transferIsError = false;
    std::string transferStatus;

    // Transactions scroll offset
    float txScrollY = 0.0f;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(Theme::Bg);

        int w = GetScreenWidth();

        if (currentScreen == Screen::MainMenu)
        {
            DrawCenteredText("ACCOUNT DATABASE (A PROJECT MADE BY AARUSH NANDI)", 95, 28, Theme::Text);
            DrawCenteredText("Welcome to your digital bank", 138, 22, Theme::Muted);

            float btnW = 360.0f;
            float btnH = 62.0f;
            float btnX = (w - btnW) / 2.0f;

            if (DrawButton({ btnX, 230, btnW, btnH }, "CREATE ACCOUNT", 22, Theme::Accent))
            {
                accountNumBuf[0] = name[0] = pin[0] = initialDepositBuf[0] = '\0';
                accountCreated = accountCreateError = false;
                accountCreateMessage.clear();
                activeField = ActiveField::None;
                currentScreen = Screen::CreateAccount;
            }

            if (DrawButton({ btnX, 315, btnW, btnH }, "LOGIN"))
            {
                loginAccountNumBuf[0] = loginPin[0] = '\0';
                loginError = false;
                loginErrorMessage.clear();
                activeField = ActiveField::None;
                currentScreen = Screen::Login;
            }

            if (DrawButton({ btnX, 400, btnW, btnH }, "EXIT"))
            {
                break;
            }
        }
        else if (currentScreen == Screen::CreateAccount)
        {
            DrawCenteredText("CREATE ACCOUNT", 40, 30, Theme::Text);

            float formW = 620.0f;
            float formX = (w - formW) / 2.0f;
            Rectangle panel = { formX, 95, formW, 600 };
            DrawRectangleRec(panel, Theme::Panel);
            DrawRectangleLinesEx(panel, 1.5f, Theme::PanelBorder);

            float fieldW = formW - 60.0f;
            float fieldX = formX + 30.0f;

            DrawTextInput({ fieldX, 145, fieldW, 46 }, "Account Number", accountNumBuf, sizeof(accountNumBuf),
                          ActiveField::CreateAccountNum, activeField, false, true, false);
            DrawTextInput({ fieldX, 235, fieldW, 46 }, "Full Name", name, sizeof(name),
                          ActiveField::CreateName, activeField);
            DrawTextInput({ fieldX, 325, fieldW, 46 }, "PIN", pin, sizeof(pin),
                          ActiveField::CreatePin, activeField, true);
            DrawTextInput({ fieldX, 415, fieldW, 46 }, "Initial Deposit", initialDepositBuf, sizeof(initialDepositBuf),
                          ActiveField::CreateDeposit, activeField, false, true, true);

            float halfW = (fieldW - 20.0f) / 2.0f;
            if (DrawButton({ fieldX, 495, halfW, 56 }, "CREATE ACCOUNT", 20, Theme::Accent))
            {
                accountCreated = accountCreateError = false;
                accountCreateMessage.clear();

                int acctNum = ParseIntSafe(accountNumBuf);
                double initDep = ParseDoubleSafe(initialDepositBuf);
                std::string accountName(name);
                std::string accountPin(pin);

                if (acctNum <= 0)
                {
                    accountCreateError = true;
                    accountCreateMessage = "Account number must be greater than 0.";
                }
                else if (accountName.empty())
                {
                    accountCreateError = true;
                    accountCreateMessage = "Please enter your name.";
                }
                else if (accountPin.empty())
                {
                    accountCreateError = true;
                    accountCreateMessage = "Please create a PIN.";
                }
                else if (initDep < 0.0)
                {
                    accountCreateError = true;
                    accountCreateMessage = "Initial deposit cannot be negative.";
                }
                else if (bank.createAccount(acctNum, accountName, accountPin, initDep))
                {
                    accountCreated = true;
                }
                else
                {
                    accountCreateError = true;
                    accountCreateMessage = "An account with this number already exists.";
                }
            }

            if (DrawButton({ fieldX + halfW + 20.0f, 495, halfW, 56 }, "BACK", 20))
            {
                activeField = ActiveField::None;
                currentScreen = Screen::MainMenu;
            }

            if (accountCreated)
            {
                char line[160];
                DrawText("Account created successfully!", static_cast<int>(fieldX), 572, 20, Theme::Success);
                std::snprintf(line, sizeof(line), "Account: %s | Balance: Rs. %.2f",
                              accountNumBuf, ParseDoubleSafe(initialDepositBuf));
                DrawText(line, static_cast<int>(fieldX), 602, 19, Theme::Text);
            }
            else if (accountCreateError)
            {
                DrawText(("ERROR: " + accountCreateMessage).c_str(), static_cast<int>(fieldX), 580, 19, Theme::Error);
            }
        }
        else if (currentScreen == Screen::Login)
        {
            DrawCenteredText("LOGIN", 75, 32, Theme::Text);

            float formW = 560.0f;
            float formX = (w - formW) / 2.0f;
            Rectangle panel = { formX, 135, formW, 410 };
            DrawRectangleRec(panel, Theme::Panel);
            DrawRectangleLinesEx(panel, 1.5f, Theme::PanelBorder);

            float fieldW = formW - 60.0f;
            float fieldX = formX + 30.0f;

            DrawTextInput({ fieldX, 195, fieldW, 48 }, "Account Number", loginAccountNumBuf, sizeof(loginAccountNumBuf),
                          ActiveField::LoginAccountNum, activeField, false, true, false);
            DrawTextInput({ fieldX, 290, fieldW, 48 }, "PIN", loginPin, sizeof(loginPin),
                          ActiveField::LoginPin, activeField, true);

            float halfW = (fieldW - 20.0f) / 2.0f;
            if (DrawButton({ fieldX, 380, halfW, 58 }, "LOGIN", 20, Theme::Accent))
            {
                loginError = false;
                loginErrorMessage.clear();

                int acctNum = ParseIntSafe(loginAccountNumBuf);
                Account* account = bank.findAccount(acctNum);

                if (account == nullptr)
                {
                    loginError = true;
                    loginErrorMessage = "Account not found.";
                }
                else if (!account->checkPin(std::string(loginPin)))
                {
                    loginError = true;
                    loginErrorMessage = "Incorrect PIN.";
                }
                else
                {
                    loggedInAccount = account;
                    loginPin[0] = '\0';
                    activeField = ActiveField::None;
                    currentScreen = Screen::Dashboard;
                }
            }

            if (DrawButton({ fieldX + halfW + 20.0f, 380, halfW, 58 }, "BACK", 20))
            {
                activeField = ActiveField::None;
                currentScreen = Screen::MainMenu;
            }

            if (loginError)
            {
                DrawText(("ERROR: " + loginErrorMessage).c_str(), static_cast<int>(fieldX), 468, 20, Theme::Error);
            }
        }
        else if (currentScreen == Screen::Dashboard && loggedInAccount != nullptr)
        {
            DrawCenteredText("ACCOUNT DASHBOARD", 45, 30, Theme::Text);
            DrawCenteredText(("Welcome, " + loggedInAccount->getName() + "!").c_str(), 88, 22, Theme::Muted);

            char info[160];
            std::snprintf(info, sizeof(info), "Account Number: %d    |    Current Balance: Rs. %.2f",
                          loggedInAccount->getAccountNumber(), loggedInAccount->getBalance());
            DrawCenteredText(info, 138, 22, Theme::Success);

            float gap = 20.0f;
            float btnW = 270.0f;
            float btnH = 66.0f;
            float leftX = (w - (btnW * 2.0f + gap)) / 2.0f;
            float rightX = leftX + btnW + gap;

            if (DrawButton({ leftX, 210, btnW, btnH }, "DEPOSIT"))
            {
                depositBuf[0] = '\0';
                depositMessage = depositIsError = false;
                depositStatus.clear();
                activeField = ActiveField::None;
                currentScreen = Screen::Deposit;
            }
            if (DrawButton({ rightX, 210, btnW, btnH }, "WITHDRAW"))
            {
                withdrawBuf[0] = '\0';
                withdrawMessage = withdrawIsError = false;
                withdrawStatus.clear();
                activeField = ActiveField::None;
                currentScreen = Screen::Withdraw;
            }
            if (DrawButton({ leftX, 300, btnW, btnH }, "TRANSFER MONEY"))
            {
                recipientBuf[0] = transferAmountBuf[0] = '\0';
                transferMessage = transferIsError = false;
                transferStatus.clear();
                activeField = ActiveField::None;
                currentScreen = Screen::Transfer;
            }
            if (DrawButton({ rightX, 300, btnW, btnH }, "TRANSACTIONS"))
            {
                txScrollY = 0.0f;
                currentScreen = Screen::Transactions;
            }
            if (DrawButton({ leftX, 390, btnW * 2.0f + gap, btnH }, "ACCOUNT DETAILS"))
            {
                currentScreen = Screen::AccountDetails;
            }
            if (DrawButton({ leftX, 480, btnW, btnH }, "LOGOUT"))
            {
                loggedInAccount = nullptr;
                loginAccountNumBuf[0] = loginPin[0] = '\0';
                currentScreen = Screen::MainMenu;
            }
            if (DrawButton({ rightX, 480, btnW, btnH }, "EXIT"))
            {
                break;
            }
        }
        else if (currentScreen == Screen::Deposit && loggedInAccount != nullptr)
        {
            DrawCenteredText("DEPOSIT MONEY", 65, 30, Theme::Text);

            float formW = 620.0f;
            float formX = (w - formW) / 2.0f;
            Rectangle panel = { formX, 125, formW, 410 };
            DrawRectangleRec(panel, Theme::Panel);
            DrawRectangleLinesEx(panel, 1.5f, Theme::PanelBorder);

            float fieldW = formW - 60.0f;
            float fieldX = formX + 30.0f;

            char bal[100];
            std::snprintf(bal, sizeof(bal), "Current Balance: Rs. %.2f", loggedInAccount->getBalance());
            DrawText(bal, static_cast<int>(fieldX), 160, 22, Theme::Success);

            DrawTextInput({ fieldX, 245, fieldW, 48 }, "Amount to Deposit", depositBuf, sizeof(depositBuf),
                          ActiveField::DepositAmount, activeField, false, true, true);

            float halfW = (fieldW - 20.0f) / 2.0f;
            if (DrawButton({ fieldX, 345, halfW, 58 }, "DEPOSIT", 20, Theme::Accent))
            {
                depositMessage = true;
                double amt = ParseDoubleSafe(depositBuf);
                if (amt <= 0.0)
                {
                    depositIsError = true;
                    depositStatus = "Invalid deposit amount.";
                }
                else
                {
                    loggedInAccount->deposit(amt);
                    loggedInAccount->addTransaction(Transaction("Deposit", amt, "Money deposited into account"));
                    bank.saveData();
                    bank.saveTransactions();
                    depositIsError = false;
                    depositStatus = "Deposit successful!";
                }
            }
            if (DrawButton({ fieldX + halfW + 20.0f, 345, halfW, 58 }, "BACK", 20))
            {
                activeField = ActiveField::None;
                currentScreen = Screen::Dashboard;
            }

            if (depositMessage)
            {
                DrawText(depositStatus.c_str(), static_cast<int>(fieldX), 445, 21,
                         depositIsError ? Theme::Error : Theme::Success);
            }
        }
        else if (currentScreen == Screen::Withdraw && loggedInAccount != nullptr)
        {
            DrawCenteredText("WITHDRAW MONEY", 65, 30, Theme::Text);

            float formW = 620.0f;
            float formX = (w - formW) / 2.0f;
            Rectangle panel = { formX, 125, formW, 410 };
            DrawRectangleRec(panel, Theme::Panel);
            DrawRectangleLinesEx(panel, 1.5f, Theme::PanelBorder);

            float fieldW = formW - 60.0f;
            float fieldX = formX + 30.0f;

            char bal[100];
            std::snprintf(bal, sizeof(bal), "Current Balance: Rs. %.2f", loggedInAccount->getBalance());
            DrawText(bal, static_cast<int>(fieldX), 160, 22, Theme::Success);

            DrawTextInput({ fieldX, 245, fieldW, 48 }, "Amount to Withdraw", withdrawBuf, sizeof(withdrawBuf),
                          ActiveField::WithdrawAmount, activeField, false, true, true);

            float halfW = (fieldW - 20.0f) / 2.0f;
            if (DrawButton({ fieldX, 345, halfW, 58 }, "WITHDRAW", 20, Theme::Accent))
            {
                withdrawMessage = true;
                double amt = ParseDoubleSafe(withdrawBuf);
                if (amt <= 0.0)
                {
                    withdrawIsError = true;
                    withdrawStatus = "Invalid withdrawal amount.";
                }
                else if (loggedInAccount->withdraw(amt))
                {
                    loggedInAccount->addTransaction(Transaction("Withdrawal", amt, "Money withdrawn from account"));
                    bank.saveData();
                    bank.saveTransactions();
                    withdrawIsError = false;
                    withdrawStatus = "Withdrawal successful!";
                }
                else
                {
                    withdrawIsError = true;
                    withdrawStatus = "Withdrawal failed. Insufficient balance.";
                }
            }
            if (DrawButton({ fieldX + halfW + 20.0f, 345, halfW, 58 }, "BACK", 20))
            {
                activeField = ActiveField::None;
                currentScreen = Screen::Dashboard;
            }

            if (withdrawMessage)
            {
                DrawText(withdrawStatus.c_str(), static_cast<int>(fieldX), 445, 21,
                         withdrawIsError ? Theme::Error : Theme::Success);
            }
        }
        else if (currentScreen == Screen::Transfer && loggedInAccount != nullptr)
        {
            DrawCenteredText("TRANSFER MONEY", 55, 30, Theme::Text);

            float formW = 650.0f;
            float formX = (w - formW) / 2.0f;
            Rectangle panel = { formX, 110, formW, 490 };
            DrawRectangleRec(panel, Theme::Panel);
            DrawRectangleLinesEx(panel, 1.5f, Theme::PanelBorder);

            float fieldW = formW - 60.0f;
            float fieldX = formX + 30.0f;

            char bal[100];
            std::snprintf(bal, sizeof(bal), "Your Balance: Rs. %.2f", loggedInAccount->getBalance());
            DrawText(bal, static_cast<int>(fieldX), 145, 22, Theme::Success);

            DrawTextInput({ fieldX, 225, fieldW, 48 }, "Recipient Account Number", recipientBuf, sizeof(recipientBuf),
                          ActiveField::TransferRecipient, activeField, false, true, false);
            DrawTextInput({ fieldX, 320, fieldW, 48 }, "Amount", transferAmountBuf, sizeof(transferAmountBuf),
                          ActiveField::TransferAmount, activeField, false, true, true);

            float halfW = (fieldW - 20.0f) / 2.0f;
            if (DrawButton({ fieldX, 415, halfW, 58 }, "TRANSFER", 20, Theme::Accent))
            {
                transferMessage = true;
                int recipientNum = ParseIntSafe(recipientBuf);
                double amt = ParseDoubleSafe(transferAmountBuf);

                if (recipientNum <= 0)
                {
                    transferIsError = true;
                    transferStatus = "Invalid recipient account.";
                }
                else if (recipientNum == loggedInAccount->getAccountNumber())
                {
                    transferIsError = true;
                    transferStatus = "You cannot transfer money to your own account.";
                }
                else if (amt <= 0.0)
                {
                    transferIsError = true;
                    transferStatus = "Invalid transfer amount.";
                }
                else
                {
                    Account* recipient = bank.findAccount(recipientNum);
                    if (recipient == nullptr)
                    {
                        transferIsError = true;
                        transferStatus = "Recipient account not found.";
                    }
                    else if (!loggedInAccount->withdraw(amt))
                    {
                        transferIsError = true;
                        transferStatus = "Transfer failed. Insufficient balance.";
                    }
                    else
                    {
                        recipient->deposit(amt);
                        loggedInAccount->addTransaction(Transaction("Transfer", amt, "Sent to " + recipient->getName()));
                        recipient->addTransaction(Transaction("Transfer", amt, "Received from " + loggedInAccount->getName()));
                        bank.saveData();
                        bank.saveTransactions();
                        transferIsError = false;
                        transferStatus = "Transfer successful!";
                    }
                }
            }
            if (DrawButton({ fieldX + halfW + 20.0f, 415, halfW, 58 }, "BACK", 20))
            {
                activeField = ActiveField::None;
                currentScreen = Screen::Dashboard;
            }

            if (transferMessage)
            {
                DrawText(transferStatus.c_str(), static_cast<int>(fieldX), 515, 20,
                         transferIsError ? Theme::Error : Theme::Success);
            }
        }
        else if (currentScreen == Screen::Transactions && loggedInAccount != nullptr)
        {
            DrawCenteredText("TRANSACTION HISTORY", 40, 30, Theme::Text);

            Rectangle listBox = { 60.0f, 95.0f, static_cast<float>(w - 120), 530.0f };
            DrawRectangleRec(listBox, Theme::Panel);
            DrawRectangleLinesEx(listBox, 1.5f, Theme::PanelBorder);

            const auto& transactions = loggedInAccount->getTransactions();
            float rowHeight = 105.0f;
            float contentHeight = transactions.size() * rowHeight;
            float maxScroll = std::max(0.0f, contentHeight - (listBox.height - 20.0f));

            if (CheckCollisionPointRec(GetMousePosition(), listBox))
            {
                txScrollY -= GetMouseWheelMove() * 45.0f;
                txScrollY = std::clamp(txScrollY, 0.0f, maxScroll);
            }

            BeginScissorMode(static_cast<int>(listBox.x + 1), static_cast<int>(listBox.y + 1),
                             static_cast<int>(listBox.width - 2), static_cast<int>(listBox.height - 2));

            if (transactions.empty())
            {
                DrawCenteredText("No transactions found.", static_cast<int>(listBox.y + 240), 22, Theme::Muted);
            }
            else
            {
                for (size_t i = 0; i < transactions.size(); ++i)
                {
                    const Transaction& tx = transactions[i];
                    float y = listBox.y + 16.0f + i * rowHeight - txScrollY;

                    char hdr[80], amtStr[100];
                    std::snprintf(hdr, sizeof(hdr), "Transaction #%zu  |  Type: %s", i + 1, tx.getType().c_str());
                    std::snprintf(amtStr, sizeof(amtStr), "Amount: Rs. %.2f  |  Details: %s",
                                  tx.getAmount(), tx.getDetails().c_str());

                    DrawText(hdr, static_cast<int>(listBox.x + 24), static_cast<int>(y), 20, Theme::Text);
                    DrawText(amtStr, static_cast<int>(listBox.x + 24), static_cast<int>(y + 30), 19, Theme::Muted);
                    DrawLine(static_cast<int>(listBox.x + 20), static_cast<int>(y + 78),
                             static_cast<int>(listBox.x + listBox.width - 20), static_cast<int>(y + 78),
                             Theme::PanelBorder);
                }
            }

            EndScissorMode();

            if (DrawButton({ 60.0f, 650.0f, 340.0f, 60.0f }, "BACK TO DASHBOARD", 20))
            {
                currentScreen = Screen::Dashboard;
            }
        }
        else if (currentScreen == Screen::AccountDetails && loggedInAccount != nullptr)
        {
            DrawCenteredText("ACCOUNT DETAILS", 50, 30, Theme::Text);

            float boxW = 660.0f;
            float boxX = (w - boxW) / 2.0f;
            Rectangle panel = { boxX, 105, boxW, 540 };
            DrawRectangleRec(panel, Theme::Panel);
            DrawRectangleLinesEx(panel, 1.5f, Theme::PanelBorder);

            int x = static_cast<int>(boxX + 36);
            DrawText("ACCOUNT INFORMATION", x, 135, 22, Theme::Accent);
            DrawLine(x, 168, static_cast<int>(boxX + boxW - 36), 168, Theme::PanelBorder);

            char buf[160];
            DrawText("Account Number", x, 195, 18, Theme::Muted);
            std::snprintf(buf, sizeof(buf), "%d", loggedInAccount->getAccountNumber());
            DrawText(buf, x, 220, 24, Theme::Text);

            DrawText("Account Holder", x, 270, 18, Theme::Muted);
            DrawText(loggedInAccount->getName().c_str(), x, 295, 24, Theme::Text);

            DrawText("Current Balance", x, 345, 18, Theme::Muted);
            std::snprintf(buf, sizeof(buf), "Rs. %.2f", loggedInAccount->getBalance());
            DrawText(buf, x, 370, 24, Theme::Success);

            DrawText("Number of Transactions", x, 420, 18, Theme::Muted);
            std::snprintf(buf, sizeof(buf), "%zu", loggedInAccount->getTransactions().size());
            DrawText(buf, x, 445, 24, Theme::Text);

            if (DrawButton({ boxX + 30.0f, 545.0f, boxW - 60.0f, 62.0f }, "BACK TO DASHBOARD", 20, Theme::Accent))
            {
                currentScreen = Screen::Dashboard;
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
