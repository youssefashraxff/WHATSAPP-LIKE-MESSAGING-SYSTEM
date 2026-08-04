#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <fstream>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <map>
using namespace std;
using namespace std::chrono;


// ========================
//       USER CLASS
// ========================
class User
{
private:
    string username;
    string password;
    string phoneNumber;
    string status;
    string lastSeen;

public:
    User()
    {
        username = "";
        password = "";
        phoneNumber = "";
        status = "Offline";
        updateLastSeen();
    }

    User(string uname, string pwd, string phone)
    {
        username = uname;
        password = pwd;
        phoneNumber = phone;
        status = "Offline";
        updateLastSeen();
    }

    string getUsername() const
    {
        // TODO: Implement getter
        return username;
    }

    string getPhoneNumber() const
    {
        // TODO: Implement getter
        return phoneNumber;
    }

    string getStatus() const
    {
        // TODO: Implement getter
        return status;
    }

    string getLastSeen() const
    {
        // TODO: Implement getter
        return lastSeen;
    }

    void setStatus(string newStatus)
    {
        // TODO: Implement setter
        status = newStatus;
    }

    void setPhoneNumber(string phone)
    {
        // TODO: Implement setter
        phoneNumber = phone;
    }

    void updateLastSeen()
    {
        time_t now = time(0);
        lastSeen = ctime(&now);
    }

    bool checkPassword(string pwd) const
    {
        // TODO: Implement password check
        return password == pwd;
    }

    void changePassword(string newPwd)
    {
        // TODO: Implement password change
        password = newPwd;
    }
};

// ========================
//      MESSAGE CLASS
// ========================
class Message
{
private:
    string sender;
    string content;
    string timestamp;
    string status;
    Message* replyTo;

public:
    Message()
    {
        sender = "";
        content = "";
        timestamp = "";
        status = "";
        replyTo = nullptr;
    }

    Message(string sender, string content)
    {
        this->sender = sender;
        this->content = content;
        this->status = "sent";
        this->replyTo = nullptr;
        setNowDateTime();

    }
    void setNowDateTime()
    {
        auto now = system_clock::now();
        time_t t = system_clock::to_time_t(now);
        stringstream ss;
        ss << put_time(localtime(&t), "%Y-%m-%d %H:%M:%S");
        this->timestamp = ss.str();
    }

    string getContent() const
    {

        return this->content;
    }

    string getSender() const
    {

        return this->sender;
    }

    string getTimestamp() const
    {

        return this->timestamp;
    }

    string getStatus() const
    {
        return this->status;
    }

    Message* getReplyTo() const
    {

        return this->replyTo;
    }

    void setStatus(string status)
    {
        this->status = status;
    }

    void setReplyTo(Message* replyTo)
    {
        this->replyTo = replyTo;
    }

    void updateTimestamp()
    {
        setNowDateTime();
    }

    void display() const
    {
        cout << "[" << timestamp << "] " << sender << " (" << status << "): " << content << endl;
        if (replyTo != nullptr)
        {
            cout << "    -> replying to " << replyTo->sender << ": \"" << replyTo->content << "\"" << endl;
        }
    }

    void addEmoji(string emojiCode)
    {
        static map<string, string> emojiMap =
        {
            {":)", "\U0001F60A"},
            {":(", "\U0001F61E"},
            {":D", "\U0001F603"},
            {"<3", "❤️"},
            {":thumbsup:", "\U0001F44D"}
        };
        string emoji = emojiMap[emojiCode];
    }
};

// ========================
//       CHAT CLASS (BASE)
// ========================
class Chat
{
protected:
    vector<string> participants;
    vector<Message> messages;
    string chatName;

public:
    Chat()
    {
        // TODO: Implement default constructor
        chatName = "Unnamed Chat";
    }

    Chat(vector<string> users, string name)
    {
        // TODO: Implement parameterized constructor
        participants = users;
        chatName = name;
    }

    void addMessage(const Message& msg)
    {
        // TODO: Implement message addition
        messages.push_back(msg);
    }

    bool deleteMessage(int index, const string& username)
    {
        // TODO: Implement message deletion
        if (index >= 0 && index < messages.size())
        {
            if (messages[index].getSender() == username)
            {
                messages.erase(messages.begin() + index);
                return true;
            }
        }
        return false;
    }

    virtual void displayChat() const
    {
        // TODO: Implement chat display
        cout << "Chat Name: " << chatName << endl;
        cout << "Participants: ";
        for (int i = 0; i < participants.size(); ++i)
        {
            cout << participants[i] << " ";
        }
        cout << endl;
        cout << "Messages: " << endl;
        for (int i = 0; i < messages.size(); ++i)
        {
            cout << "[" << messages[i].getTimestamp() << "] " << messages[i].getSender() << ": " << messages[i].getContent() << endl;
        }
    }

    vector<Message> searchMessages(string keyword) const
    {
        // TODO: Implement message search
        vector<Message> foundMessages;
        for(const Message& msg : messages)
        {
            if(msg.getContent().find(keyword) != string::npos)
            {
                foundMessages.push_back(msg);
            }
        }
        return foundMessages;
    }

    void exportToFile(const string& filename) const
    {
        // TODO: Implement export to file
        <<<<<<< HEAD
        fstream file(filename);
        if (file.is_open())
        {
            =======
                ofstream file(filename);
            if (file.is_open())
            {
                >>>>>>> main
                file << "Chat Name: " << chatName << endl;
                file << "Participants: ";
                for (const string& participant : participants)
                {
                    file << participant << " ";
                }
                file << endl;
                file << "Messages: " << endl;
                for (const Message& message : messages)
                {
                    file << "[" << message.getTimestamp() << "] " << message.getSender() << ": " << message.getContent() << endl;
                }
                file.close();
            }
            else
            {
                cout << "Unable to open file " << filename << " for writing." << endl;
            }
        }
    };

// ========================
//     PRIVATE CHAT CLASS
// ========================
    class PrivateChat : public Chat
    {
    private:
        string user1;
        string user2;

    public:
        PrivateChat(string u1, string u2)
        {
            // TODO: Implement constructor
        }

        void displayChat() const override
        {
            // TODO: Implement private chat display
        }

        void showTypingIndicator(const string& username) const
        {
            // TODO: Implement typing indicator
        }
    };

// ========================
//      GROUP CHAT CLASS
// ========================
    class GroupChat : public Chat
    {
    private:
        vector<string> admins;
        string description;

    public:
        <<<<<<< HEAD
        GroupChat(vector<string> users, string name, string creator)
        {
            =======
                GroupChat(vector<string> users, string name, string creator)
                >>>>>>> main
                // TODO: Implement constructor
    :
                Chat(users, name)
            {
                if (!isParticipant(creator))
                {
                    participants.push_back(creator);
                }

                admins.push_back(creator);
                description = "";

            }

            void addAdmin(string newAdmin)
            {
                // TODO: Implement add admin
                if (!isParticipant(newAdmin))
                    return;

                if (isAdmin(newAdmin))
                    return;

                admins.push_back(newAdmin);

            }

            bool removeParticipant(const string& admin, const string& userToRemove)
            {
                // TODO: Implement remove participant
                if (!isAdmin(admin))


                    return false;
                for (size_t i = 0; i < participants.size(); i++)
                {
                    if (participants[i] == userToRemove)
                    {
                        participants.erase(participants.begin() + i);

                        for (size_t j = 0; j < admins.size(); j++)
                        {
                            if (admins[j] == userToRemove)
                            {
                                admins.erase(admins.begin() + j);
                                break;
                            }
                        }

                        return true;
                    }
                }

            }

            bool isAdmin(string username) const
            {
                // TODO: Implement admin check
                for (size_t i = 0; i < admins.size(); i++)
                {
                    if (admins[i] == username)
                        return true;
                }
                return false;
            }

            bool isParticipant(string username) const
            {
                // TODO: Implement participant check
                for (size_t i = 0; i < participants.size(); i++)
                {
                    if (participants[i] == username)
                        return true;
                }
                return false;
            }

            void setDescription(string desc)
            {
                // TODO: Implement set description
                description = desc;
            }

            void displayChat() const override
            {
                // TODO: Implement group chat display
                cout << "===== " << chatName << " =====" << endl;

                cout << "Description: " << description << endl;

                cout << "Participants: ";
                for (size_t i = 0; i < participants.size(); i++)
                {
                    cout << participants[i];
                    if (i != participants.size() - 1)
                        cout << ", ";
                }
                cout << endl;

                cout << "Admins: ";
                for (size_t i = 0; i < admins.size(); i++)
                {
                    cout << admins[i];
                    if (i != admins.size() - 1)
                        cout << ", ";
                }
                cout << endl << endl;

                cout << "Messages:" << endl;

                if (messages.empty())
                {
                    cout << "No messages yet." << endl;
                }
                else
                {
                    for (size_t i = 0; i < messages.size(); i++)
                    {
                        messages[i].display();
                    }
                }

                cout << "==========================" << endl;
            }

            void sendJoinRequest(const string& username)
            {
                // TODO: Implement join request
                if (isParticipant(username))
                {
                    cout << username << " is already a participant." << endl;
                    return;
                }

                cout << username << " requested to join the group." << endl;
            }
        };

// ========================
//    WHATSAPP APP CLASS
// ========================
        class WhatsApp
        {
        private:
            vector<User> users;
            vector<Chat*> chats;
            int currentUserIndex;

            int findUserIndex(string username) const
            {
                // TODO: Implement user search
                for (int i = 0; i < users.size(); i++)
                {
                    if (users[i].getUsername() == username)
                        return i;
                }
                return -1;
            }

            bool isLoggedIn() const
            {
                // TODO: Implement login check
                return currentUserIndex != -1;
            }

            string getCurrentUsername() const
            {
                // TODO: Implement get current user
                if (currentUserIndex != -1)
                    return users[currentUserIndex].getUsername();
                return "";
            }

        public:
            WhatsApp() : currentUserIndex(-1) {}

            void signUp()
            {
                // TODO: Implement user registration
                string username, password, phone;

                cout << "Enter username: ";
                cin >> username;

                if (findUserIndex(username) != -1)
                {
                    cout << "Username already exists.\n";
                    return;
                }

                cout << "Enter password: ";
                cin >> password;

                cout << "Enter phone number: ";
                cin >> phone;

                users.push_back(User(username, password, phone));

                cout << "User registered successfully.\n";
            }

            void login()
            {
                // TODO: Implement user login
                string username, password;

                cout << "Enter username: ";
                cin >> username;

                cout << "Enter password: ";
                cin >> password;

                int index = findUserIndex(username);

                if (index == -1)
                {
                    cout << "User not found.\n";
                    return;
                }

                if (!users[index].checkPassword(password))
                {
                    cout << "Incorrect password.\n";
                    return;
                }

                currentUserIndex = index;
                users[currentUserIndex].setStatus("Online");

                cout << "Login successful.\n";
            }

            void startPrivateChat()
            {
                // TODO: Implement private chat creation
                string username;

                cout << "Enter username: ";
                cin >> username;

                if (findUserIndex(username) == -1)
                {
                    cout << "User not found.\n";
                    return;
                }

                if (username == getCurrentUsername())
                {
                    cout << "You cannot chat with yourself.\n";
                    return;
                }
                chats.push_back(new PrivateChat(getCurrentUsername(), username));

                cout << "Private chat created successfully.\n";
            }

            void createGroup()
            {
                // TODO: Implement group creation
                string groupName;
                int n;

                cout << "Enter group name: ";
                cin.ignore();
                getline(cin, groupName);

                cout << "Enter number of participants: ";
                cin >> n;

                vector<string> participants;
                participants.push_back(getCurrentUsername());

                for (int i = 0; i < n; i++)
                {
                    string username;
                    cout << "Enter participant " << i + 1 << ": ";
                    cin >> username;

                    if (findUserIndex(username) != -1)
                        participants.push_back(username);
                    else
                        cout << "User not found.\n";
                }

                chats.push_back(new GroupChat(participants, groupName, getCurrentUsername()));

                cout << "Group created successfully.\n";
            }

            void viewChats() const
            {
                // TODO: Implement chat viewing
                if (chats.empty())
                {
                    cout << "No chats available.\n";
                    return;
                }

                cout << "\Chats\n";

                for (int i = 0; i < chats.size(); i++)
                {
                    cout << "Chat " << i + 1 << ":\n";
                    chats[i]->displayChat();

                }
            }

            void logout()
            {
                // TODO: Implement logout
                if (currentUserIndex != -1)
                {
                    users[currentUserIndex].setStatus("Offline");
                    users[currentUserIndex].updateLastSeen();
                    currentUserIndex = -1;
                    cout << "Logged out successfully.\n";
                }
            }

            void run()
            {
                while (true)
                {
                    if (!isLoggedIn())
                    {
                        cout << "\n1. Login\n2. Sign Up\n3. Exit\nChoice: ";
                        int choice;
                        cin >> choice;

                        if (choice == 1) login();
                        else if (choice == 2) signUp();
                        else if (choice == 3) break;
                    }
                    else
                    {
                        cout << "\n1. Start Private Chat\n2. Create Group\n3. View Chats\n4. Logout\nChoice: ";
                        int choice;
                        cin >> choice;

                        if (choice == 1) startPrivateChat();
                        else if (choice == 2) createGroup();
                        else if (choice == 3) viewChats();
                        else if (choice == 4) logout();
                    }
                }
            }
        };

// ========================
//          MAIN
// ========================
        int main()
        {
            WhatsApp whatsapp;
            whatsapp.run();
            return 0;
        }
