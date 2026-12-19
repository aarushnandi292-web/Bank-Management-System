#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "../include/Bank.h"

#include <GLFW/glfw3.h>

#include <string>
#include <cstdio>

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

void CenterText(const char* text)
{
    float width = ImGui::CalcTextSize(text).x;

    ImGui::SetCursorPosX(
        (ImGui::GetWindowWidth() - width) / 2.0f
    );

    ImGui::Text("%s", text);
}

int main()
{
    if (!glfwInit())
        return -1;

    glfwWindowHint(
        GLFW_CONTEXT_VERSION_MAJOR,
        3
    );

    glfwWindowHint(
        GLFW_CONTEXT_VERSION_MINOR,
        3
    );

    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE
    );

    GLFWwindow* window = glfwCreateWindow(
        1200,
        750,
        "Account Database made by Aarush Nandi",
        nullptr,
        nullptr
    );

    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();

    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();

    (void)io;

    ImGui::StyleColorsDark();

    io.FontGlobalScale = 1.35f;

    ImGui::GetStyle().WindowPadding =
        ImVec2(25, 25);

    ImGui::GetStyle().ItemSpacing =
        ImVec2(15, 15);

    ImGui::GetStyle().FramePadding =
        ImVec2(12, 10);

    ImGui_ImplGlfw_InitForOpenGL(
        window,
        true
    );

    ImGui_ImplOpenGL3_Init(
        "#version 330"
    );

    Bank bank;

    Screen currentScreen =
        Screen::MainMenu;

    Account* loggedInAccount = nullptr;

    int accountNumber = 0;

    char name[100] = "";

    char pin[20] = "";

    double initialDeposit = 0.0;

    bool accountCreated = false;

    bool accountCreateError = false;

    std::string accountCreateMessage;

    int loginAccountNumber = 0;

    char loginPin[20] = "";

    bool loginError = false;

    std::string loginErrorMessage;

    double depositAmount = 0.0;

    bool depositMessage = false;

    std::string depositStatus;

    double withdrawAmount = 0.0;

    bool withdrawMessage = false;

    std::string withdrawStatus;

    int recipientAccountNumber = 0;

    double transferAmount = 0.0;

    bool transferMessage = false;

    std::string transferStatus;

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();

        ImGui_ImplGlfw_NewFrame();

        ImGui::NewFrame();

        ImGui::SetNextWindowPos(
            ImVec2(0, 0)
        );

        ImGui::SetNextWindowSize(
            ImGui::GetIO().DisplaySize
        );

        ImGui::Begin(
            "Account Database",
            nullptr,

            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoTitleBar
        );

        if (currentScreen == Screen::MainMenu)
        {
            ImGui::SetCursorPosY(90);

            CenterText(
                "ACCOUNT DATABASE (A PROJECT MADE BY AARUSH NANDI)"
            );

            ImGui::Spacing();

            CenterText(
                "Welcome to your digital bank"
            );

            ImGui::Spacing();
            ImGui::Spacing();
            ImGui::Spacing();

            float buttonWidth = 350;

            float buttonHeight = 60;

            float buttonX =
                (ImGui::GetWindowWidth() - buttonWidth)
                / 2.0f;

            ImGui::SetCursorPosX(buttonX);

            if (ImGui::Button(
                    "CREATE ACCOUNT",
                    ImVec2(
                        buttonWidth,
                        buttonHeight
                    )))
            {
                accountNumber = 0;

                name[0] = '\0';

                pin[0] = '\0';

                initialDeposit = 0;

                accountCreated = false;

                accountCreateError = false;

                accountCreateMessage.clear();

                currentScreen =
                    Screen::CreateAccount;
            }

            ImGui::Spacing();

            ImGui::SetCursorPosX(buttonX);

            if (ImGui::Button(
                    "LOGIN",
                    ImVec2(
                        buttonWidth,
                        buttonHeight
                    )))
            {
                loginAccountNumber = 0;

                loginPin[0] = '\0';

                loginError = false;

                loginErrorMessage.clear();

                currentScreen =
                    Screen::Login;
            }

            ImGui::Spacing();

            ImGui::SetCursorPosX(buttonX);

            if (ImGui::Button(
                    "EXIT",
                    ImVec2(
                        buttonWidth,
                        buttonHeight
                    )))
            {
                glfwSetWindowShouldClose(
                    window,
                    true
                );
            }
        }

        else if (
            currentScreen ==
            Screen::CreateAccount
        )
        {
            ImGui::SetCursorPosY(45);

            CenterText(
                "CREATE ACCOUNT"
            );

            ImGui::Spacing();

            float formWidth = 600;

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - formWidth)
                / 2.0f
            );

            ImGui::BeginChild(
                "CreateAccount",
                ImVec2(
                    formWidth,
                    560
                ),
                true
            );

            ImGui::Text(
                "Account Number"
            );

            ImGui::SetNextItemWidth(-1);

            ImGui::InputInt(
                "##AccountNumber",
                &accountNumber
            );

            ImGui::Spacing();

            ImGui::Text(
                "Full Name"
            );

            ImGui::SetNextItemWidth(-1);

            ImGui::InputText(
                "##Name",
                name,
                sizeof(name)
            );

            ImGui::Spacing();

            ImGui::Text(
                "PIN"
            );

            ImGui::SetNextItemWidth(-1);

            ImGui::InputText(
                "##PIN",
                pin,
                sizeof(pin),
                ImGuiInputTextFlags_Password
            );

            ImGui::Spacing();

            ImGui::Text(
                "Initial Deposit"
            );

            ImGui::SetNextItemWidth(-1);

            ImGui::InputDouble(
                "##InitialDeposit",
                &initialDeposit,
                0,
                0,
                "%.2f"
            );

            ImGui::Spacing();
            ImGui::Spacing();

            if (ImGui::Button(
                    "CREATE ACCOUNT",
                    ImVec2(
                        290,
                        60
                    )))
            {
                accountCreated = false;

                accountCreateError = false;

                accountCreateMessage.clear();

                std::string accountName(name);

                std::string accountPin(pin);

                if (accountNumber <= 0)
                {
                    accountCreateError = true;

                    accountCreateMessage =
                        "Account number must be greater than 0.";
                }

                else if (accountName.empty())
                {
                    accountCreateError = true;

                    accountCreateMessage =
                        "Please enter your name.";
                }

                else if (accountPin.empty())
                {
                    accountCreateError = true;

                    accountCreateMessage =
                        "Please create a PIN.";
                }

                else if (initialDeposit < 0)
                {
                    accountCreateError = true;

                    accountCreateMessage =
                        "Initial deposit cannot be negative.";
                }

                else
                {
                    bool success =
                        bank.createAccount(
                            accountNumber,
                            accountName,
                            accountPin,
                            initialDeposit
                        );

                    if (success)
                    {
                        accountCreated = true;
                    }
                    else
                    {
                        accountCreateError = true;

                        accountCreateMessage =
                            "An account with this number "
                            "already exists.";
                    }
                }
            }

            ImGui::SameLine();

            if (ImGui::Button(
                    "BACK",
                    ImVec2(
                        290,
                        60
                    )))
            {
                currentScreen =
                    Screen::MainMenu;
            }

            ImGui::Spacing();

            if (accountCreated)
            {
                ImGui::Separator();

                ImGui::Text(
                    "Account created successfully!"
                );

                ImGui::Text(
                    "Account Number: %d",
                    accountNumber
                );

                ImGui::Text(
                    "Name: %s",
                    name
                );

                ImGui::Text(
                    "Balance: Rs. %.2f",
                    initialDeposit
                );
            }

            if (accountCreateError)
            {
                ImGui::Separator();

                ImGui::Text(
                    "ERROR: %s",
                    accountCreateMessage.c_str()
                );
            }

            ImGui::EndChild();
        }

        else if (
            currentScreen ==
            Screen::Login
        )
        {
            ImGui::SetCursorPosY(90);

            CenterText("LOGIN");

            ImGui::Spacing();
            ImGui::Spacing();

            float formWidth = 550;

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - formWidth)
                / 2.0f
            );

            ImGui::BeginChild(
                "LoginForm",
                ImVec2(
                    formWidth,
                    400
                ),
                true
            );

            ImGui::Text(
                "Account Number"
            );

            ImGui::SetNextItemWidth(-1);

            ImGui::InputInt(
                "##LoginAccountNumber",
                &loginAccountNumber
            );

            ImGui::Spacing();

            ImGui::Text(
                "PIN"
            );

            ImGui::SetNextItemWidth(-1);

            ImGui::InputText(
                "##LoginPin",
                loginPin,
                sizeof(loginPin),
                ImGuiInputTextFlags_Password
            );

            ImGui::Spacing();
            ImGui::Spacing();

            if (ImGui::Button(
                    "LOGIN",
                    ImVec2(
                        265,
                        60
                    )))
            {
                loginError = false;

                loginErrorMessage.clear();

                Account* account =
                    bank.findAccount(
                        loginAccountNumber
                    );

                if (account == nullptr)
                {
                    loginError = true;

                    loginErrorMessage =
                        "Account not found.";
                }

                else if (
                    !account->checkPin(
                        std::string(loginPin)
                    )
                )
                {
                    loginError = true;

                    loginErrorMessage =
                        "Incorrect PIN.";
                }

                else
                {
                    loggedInAccount =
                        account;

                    currentScreen =
                        Screen::Dashboard;

                    loginPin[0] = '\0';
                }
            }

            ImGui::SameLine();

            if (ImGui::Button(
                    "BACK",
                    ImVec2(
                        265,
                        60
                    )))
            {
                currentScreen =
                    Screen::MainMenu;
            }

            if (loginError)
            {
                ImGui::Separator();

                ImGui::Text(
                    "ERROR: %s",
                    loginErrorMessage.c_str()
                );
            }

            ImGui::EndChild();
        }

        else if (
            currentScreen ==
            Screen::Dashboard
        )
        {
            if (loggedInAccount != nullptr)
            {
                ImGui::SetCursorPosY(45);

                CenterText(
                    "ACCOUNT DASHBOARD"
                );

                ImGui::Spacing();

                CenterText(
                    ("Welcome, " +
                     loggedInAccount->getName() +
                     "!").c_str()
                );

                ImGui::Spacing();
                ImGui::Separator();
                ImGui::Spacing();

                ImGui::Text(
                    "Account Number: %d",
                    loggedInAccount->getAccountNumber()
                );

                ImGui::Spacing();

                ImGui::Text(
                    "Current Balance: Rs. %.2f",
                    loggedInAccount->getBalance()
                );

                ImGui::Spacing();
                ImGui::Spacing();

                float buttonWidth = 260;

                float buttonHeight = 65;

                if (ImGui::Button(
                        "DEPOSIT",
                        ImVec2(
                            buttonWidth,
                            buttonHeight
                        )))
                {
                    depositAmount = 0;

                    depositMessage = false;

                    depositStatus.clear();

                    currentScreen =
                        Screen::Deposit;
                }

                ImGui::SameLine();

                if (ImGui::Button(
                        "WITHDRAW",
                        ImVec2(
                            buttonWidth,
                            buttonHeight
                        )))
                {
                    withdrawAmount = 0;

                    withdrawMessage = false;

                    withdrawStatus.clear();

                    currentScreen =
                        Screen::Withdraw;
                }

                ImGui::Spacing();

                if (ImGui::Button(
                        "TRANSFER MONEY",
                        ImVec2(
                            buttonWidth,
                            buttonHeight
                        )))
                {
                    recipientAccountNumber = 0;

                    transferAmount = 0;

                    transferMessage = false;

                    transferStatus.clear();

                    currentScreen =
                        Screen::Transfer;
                }

                ImGui::SameLine();

                if (ImGui::Button(
                        "TRANSACTIONS",
                        ImVec2(
                            buttonWidth,
                            buttonHeight
                        )))
                {
                    currentScreen =
                        Screen::Transactions;
                }

                ImGui::Spacing();

                if (ImGui::Button(
                        "ACCOUNT DETAILS",
                        ImVec2(
                            buttonWidth * 2 + 15,
                            buttonHeight
                        )))
                {
                    currentScreen =
                        Screen::AccountDetails;
                }

                ImGui::Spacing();

                if (ImGui::Button(
                        "LOGOUT",
                        ImVec2(
                            buttonWidth,
                            buttonHeight
                        )))
                {
                    loggedInAccount = nullptr;

                    loginAccountNumber = 0;

                    loginPin[0] = '\0';

                    currentScreen =
                        Screen::MainMenu;
                }

                ImGui::SameLine();

                if (ImGui::Button(
                        "EXIT",
                        ImVec2(
                            buttonWidth,
                            buttonHeight
                        )))
                {
                    glfwSetWindowShouldClose(
                        window,
                        true
                    );
                }
            }
        }

        else if (
            currentScreen ==
            Screen::Deposit
        )
        {
            ImGui::SetCursorPosY(70);

            CenterText(
                "DEPOSIT MONEY"
            );

            ImGui::Spacing();

            float formWidth = 600;

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - formWidth)
                / 2.0f
            );

            ImGui::BeginChild(
                "DepositForm",
                ImVec2(
                    formWidth,
                    450
                ),
                true
            );

            ImGui::Text(
                "Current Balance: Rs. %.2f",
                loggedInAccount->getBalance()
            );

            ImGui::Spacing();

            ImGui::Text(
                "Amount to Deposit"
            );

            ImGui::SetNextItemWidth(-1);

            ImGui::InputDouble(
                "##DepositAmount",
                &depositAmount,
                0,
                0,
                "%.2f"
            );

            ImGui::Spacing();
            ImGui::Spacing();

            if (ImGui::Button(
                    "DEPOSIT",
                    ImVec2(
                        285,
                        60
                    )))
            {
                depositMessage = true;

                if (depositAmount <= 0)
                {
                    depositStatus =
                        "Invalid deposit amount.";
                }
                else
                {
                    loggedInAccount->deposit(
                        depositAmount
                    );

                    loggedInAccount->addTransaction(
                        Transaction(
                            "Deposit",
                            depositAmount,
                            "Money deposited into account"
                        )
                    );

                    bank.saveData();

                    bank.saveTransactions();

                    depositStatus =
                        "Deposit successful!";
                }
            }

            ImGui::SameLine();

            if (ImGui::Button(
                    "BACK",
                    ImVec2(
                        285,
                        60
                    )))
            {
                currentScreen =
                    Screen::Dashboard;
            }

            if (depositMessage)
            {
                ImGui::Separator();

                ImGui::Text(
                    "%s",
                    depositStatus.c_str()
                );
            }

            ImGui::EndChild();
        }

        else if (
            currentScreen ==
            Screen::Withdraw
        )
        {
            ImGui::SetCursorPosY(70);

            CenterText(
                "WITHDRAW MONEY"
            );

            ImGui::Spacing();

            float formWidth = 600;

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - formWidth)
                / 2.0f
            );

            ImGui::BeginChild(
                "WithdrawForm",
                ImVec2(
                    formWidth,
                    450
                ),
                true
            );

            ImGui::Text(
                "Current Balance: Rs. %.2f",
                loggedInAccount->getBalance()
            );

            ImGui::Spacing();

            ImGui::Text(
                "Amount to Withdraw"
            );

            ImGui::SetNextItemWidth(-1);

            ImGui::InputDouble(
                "##WithdrawAmount",
                &withdrawAmount,
                0,
                0,
                "%.2f"
            );

            ImGui::Spacing();
            ImGui::Spacing();

            if (ImGui::Button(
                    "WITHDRAW",
                    ImVec2(
                        285,
                        60
                    )))
            {
                withdrawMessage = true;

                if (withdrawAmount <= 0)
                {
                    withdrawStatus =
                        "Invalid withdrawal amount.";
                }

                else if (
                    loggedInAccount->withdraw(
                        withdrawAmount
                    ))
                {
                    loggedInAccount->addTransaction(
                        Transaction(
                            "Withdrawal",
                            withdrawAmount,
                            "Money withdrawn from account"
                        )
                    );

                    bank.saveData();

                    bank.saveTransactions();

                    withdrawStatus =
                        "Withdrawal successful!";
                }

                else
                {
                    withdrawStatus =
                        "Withdrawal failed. "
                        "Insufficient balance.";
                }
            }

            ImGui::SameLine();

            if (ImGui::Button(
                    "BACK",
                    ImVec2(
                        285,
                        60
                    )))
            {
                currentScreen =
                    Screen::Dashboard;
            }

            if (withdrawMessage)
            {
                ImGui::Separator();

                ImGui::Text(
                    "%s",
                    withdrawStatus.c_str()
                );
            }

            ImGui::EndChild();
        }

        else if (
            currentScreen ==
            Screen::Transfer
        )
        {
            ImGui::SetCursorPosY(60);

            CenterText(
                "TRANSFER MONEY"
            );

            ImGui::Spacing();

            float formWidth = 650;

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - formWidth)
                / 2.0f
            );

            ImGui::BeginChild(
                "TransferForm",
                ImVec2(
                    formWidth,
                    500
                ),
                true
            );

            ImGui::Text(
                "Your Balance: Rs. %.2f",
                loggedInAccount->getBalance()
            );

            ImGui::Spacing();

            ImGui::Text(
                "Recipient Account Number"
            );

            ImGui::SetNextItemWidth(-1);

            ImGui::InputInt(
                "##Recipient",
                &recipientAccountNumber
            );

            ImGui::Spacing();

            ImGui::Text(
                "Amount"
            );

            ImGui::SetNextItemWidth(-1);

            ImGui::InputDouble(
                "##TransferAmount",
                &transferAmount,
                0,
                0,
                "%.2f"
            );

            ImGui::Spacing();
            ImGui::Spacing();

            if (ImGui::Button(
                    "TRANSFER",
                    ImVec2(
                        310,
                        60
                    )))
            {
                transferMessage = true;

                if (recipientAccountNumber <= 0)
                {
                    transferStatus =
                        "Invalid recipient account.";
                }

                else if (
                    recipientAccountNumber ==
                    loggedInAccount->getAccountNumber()
                )
                {
                    transferStatus =
                        "You cannot transfer money "
                        "to your own account.";
                }

                else if (transferAmount <= 0)
                {
                    transferStatus =
                        "Invalid transfer amount.";
                }

                else
                {
                    Account* recipient =
                        bank.findAccount(
                            recipientAccountNumber
                        );

                    if (recipient == nullptr)
                    {
                        transferStatus =
                            "Recipient account not found.";
                    }

                    else if (
                        !loggedInAccount->withdraw(
                            transferAmount
                        ))
                    {
                        transferStatus =
                            "Transfer failed. "
                            "Insufficient balance.";
                    }

                    else
                    {
                        recipient->deposit(
                            transferAmount
                        );

                        loggedInAccount->addTransaction(
                            Transaction(
                                "Transfer",
                                transferAmount,
                                "Sent to " +
                                recipient->getName()
                            )
                        );

                        recipient->addTransaction(
                            Transaction(
                                "Transfer",
                                transferAmount,
                                "Received from " +
                                loggedInAccount->getName()
                            )
                        );

                        bank.saveData();

                        bank.saveTransactions();

                        transferStatus =
                            "Transfer successful!";
                    }
                }
            }

            ImGui::SameLine();

            if (ImGui::Button(
                    "BACK",
                    ImVec2(
                        310,
                        60
                    )))
            {
                currentScreen =
                    Screen::Dashboard;
            }

            if (transferMessage)
            {
                ImGui::Separator();

                ImGui::Text(
                    "%s",
                    transferStatus.c_str()
                );
            }

            ImGui::EndChild();
        }

        else if (
            currentScreen ==
            Screen::Transactions
        )
        {
            ImGui::SetCursorPosY(50);

            CenterText(
                "TRANSACTION HISTORY"
            );

            ImGui::Spacing();

            ImGui::BeginChild(
                "TransactionList",
                ImVec2(
                    -1,
                    500
                ),
                true
            );

            const auto& transactions =
                loggedInAccount->getTransactions();

            if (transactions.empty())
            {
                CenterText(
                    "No transactions found."
                );
            }
            else
            {
                for (
                    size_t i = 0;
                    i < transactions.size();
                    ++i
                )
                {
                    const Transaction& transaction =
                        transactions[i];

                    ImGui::Separator();

                    ImGui::Text(
                        "Transaction #%zu",
                        i + 1
                    );

                    ImGui::Text(
                        "Type: %s",
                        transaction.getType().c_str()
                    );

                    ImGui::Text(
                        "Amount: Rs. %.2f",
                        transaction.getAmount()
                    );

                    ImGui::Text(
                        "Details: %s",
                        transaction.getDetails().c_str()
                    );

                    ImGui::Spacing();
                }
            }

            ImGui::EndChild();

            ImGui::Spacing();

            if (ImGui::Button(
                    "BACK TO DASHBOARD",
                    ImVec2(
                        350,
                        60
                    )))
            {
                currentScreen =
                    Screen::Dashboard;
            }
        }

        else if (
            currentScreen ==
            Screen::AccountDetails
        )
        {
            ImGui::SetCursorPosY(60);

            CenterText(
                "ACCOUNT DETAILS"
            );

            ImGui::Spacing();

            float detailsWidth = 650;

            ImGui::SetCursorPosX(
                (ImGui::GetWindowWidth() - detailsWidth)
                / 2.0f
            );

            ImGui::BeginChild(
                "AccountDetails",
                ImVec2(
                    detailsWidth,
                    500
                ),
                true
            );

            ImGui::Text(
                "ACCOUNT INFORMATION"
            );

            ImGui::Separator();

            ImGui::Spacing();

            ImGui::Text(
                "Account Number"
            );

            ImGui::Text(
                "%d",
                loggedInAccount->getAccountNumber()
            );

            ImGui::Spacing();

            ImGui::Text(
                "Account Holder"
            );

            ImGui::Text(
                "%s",
                loggedInAccount->getName().c_str()
            );

            ImGui::Spacing();

            ImGui::Text(
                "Current Balance"
            );

            ImGui::Text(
                "Rs. %.2f",
                loggedInAccount->getBalance()
            );

            ImGui::Spacing();

            ImGui::Text(
                "Number of Transactions"
            );

            ImGui::Text(
                "%zu",
                loggedInAccount->getTransactions().size()
            );

            ImGui::Spacing();
            ImGui::Spacing();

            if (ImGui::Button(
                    "BACK TO DASHBOARD",
                    ImVec2(
                        600,
                        60
                    )))
            {
                currentScreen =
                    Screen::Dashboard;
            }

            ImGui::EndChild();
        }

        ImGui::End();

        ImGui::Render();

        int displayWidth;

        int displayHeight;

        glfwGetFramebufferSize(
            window,
            &displayWidth,
            &displayHeight
        );

        glViewport(
            0,
            0,
            displayWidth,
            displayHeight
        );

        glClearColor(
            0.04f,
            0.04f,
            0.06f,
            1.0f
        );

        glClear(
            GL_COLOR_BUFFER_BIT
        );

        ImGui_ImplOpenGL3_RenderDrawData(
            ImGui::GetDrawData()
        );

        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();

    ImGui_ImplGlfw_Shutdown();

    ImGui::DestroyContext();

    glfwDestroyWindow(window);

    glfwTerminate();

    return 0;
}