#include <iostream>
#include <vector>
#include <string>
#define _CRT_SECURE_NO_WARNINGS
#include <ctime>
#include <fstream>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <map>
using namespace std;
using namespace std::chrono;


// ========================
//        USER CLASS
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

    if (emojiMap.count(emojiCode))
    {
        size_t pos = content.find(emojiCode);

        if (pos != string::npos)
        {
            content.replace(
                pos,
                emojiCode.length(),
                emojiMap[emojiCode]);
        }
    }
}
};

// ========================
//        CHAT CLASS (BASE)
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
        chatName = "";
    }

    Chat(vector<string> users, string name)
    {
        // TODO: Implement parameterized constructor
        participants = users;
        chatName = name;
    }

    virtual ~Chat() {}
    virtual bool isSameChat(string u1, string u2) const
    {
        return false;
    }

    void addMessage(const Message& msg)
    {
        // TODO: Implement message addition
        messages.push_back(msg);
    }

    bool deleteMessage(int index, const string& username)
{
    if (index >= 0 && index < (int)messages.size())
    {
        if (messages[index].getSender() == username)
        {
            Message* deletedMessage = &messages[index];

            for (int i = 0; i < (int)messages.size(); i++)
            {
                if (messages[i].getReplyTo() == deletedMessage)
                {
                    messages[i].setReplyTo(nullptr);
                }
            }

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
        ofstream file(filename);
        if (file.is_open())
        {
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
//      PRIVATE CHAT CLASS
// ========================
class PrivateChat : public Chat
{
private:
    string user1;
    string user2;

public:
    PrivateChat(string u1, string u2)
    {
        user1 = u1;
        user2 = u2;

        participants.push_back(user1);
        participants.push_back(user2);

        chatName = "Chat between " + user1 + " and " + user2;
    }

bool isSameChat(string u1, string u2) const override
{
    return (user1 == u1 && user2 == u2) ||
           (user1 == u2 && user2 == u1);
}
    void displayChat() const override
    {
        cout << "Private Chat" << endl;
        cout << "Chat Name: " << chatName << endl;
        cout << "Participants: " << user1 << ", " << user2 << endl;

        for (int i = 0; i < (int)messages.size(); i++)
        {
            messages[i].display();
        }
    }

    void showTypingIndicator(const string& username) const
    {
        cout << "[" << username << "] is typing..." << endl;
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
    GroupChat(vector<string> users, string name, string creator)
        : Chat(users, name)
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
        if (!isParticipant(newAdmin))
        {
            return;
        }

        if (isAdmin(newAdmin))
        {
            return;
        }

        admins.push_back(newAdmin);
    }

    bool removeParticipant(const string& admin, const string& userToRemove)
    {
        if (!isAdmin(admin))
        {
            return false;
        }

        for (int i = 0; i < (int)participants.size(); i++)
        {
            if (participants[i] == userToRemove)
            {
                participants.erase(participants.begin() + i);

                for (int j = 0; j < (int)admins.size(); j++)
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

        return false;
    }

    bool isAdmin(string username) const
    {
        for (int i = 0; i < (int)admins.size(); i++)
        {
            if (admins[i] == username)
            {
                return true;
            }
        }

        return false;
    }

    bool isParticipant(string username) const
    {
        for (int i = 0; i < (int)participants.size(); i++)
        {
            if (participants[i] == username)
            {
                return true;
            }
        }

        return false;
    }

    void setDescription(string desc)
    {
        description = desc;
    }

    void displayChat() const override
    {
        cout << "===== " << chatName << " =====" << endl;
        cout << "Description: " << description << endl;

        cout << "Participants: ";
        for (int i = 0; i < (int)participants.size(); i++)
        {
            cout << participants[i];

            if (i != (int)participants.size() - 1)
            {
                cout << ", ";
            }
        }

        cout << endl;

        cout << "Admins: ";
        for (int i = 0; i < (int)admins.size(); i++)
        {
            cout << admins[i];

            if (i != (int)admins.size() - 1)
            {
                cout << ", ";
            }
        }

        cout << endl;
        cout << "Messages:" << endl;

        if (messages.empty())
        {
            cout << "No messages yet." << endl;
        }
        else
        {
            for (int i = 0; i < (int)messages.size(); i++)
            {
                messages[i].display();
            }
        }

        cout << "==========================" << endl;
    }

    void sendJoinRequest(const string& username)
    {
        if (isParticipant(username))
        {
            cout << username << " is already a participant." << endl;
            return;
        }

        cout << username << " requested to join the group." << endl;
    }
};

// ========================
//     WHATSAPP APP CLASS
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

bool privateChatExists(string user1, string user2)
{
    for (int i = 0; i < chats.size(); i++)
    {
        if (chats[i]->isSameChat(user1, user2))
        {
            return true;
        }
    }

    return false;
}

public:
    WhatsApp() : currentUserIndex(-1) {}

    ~WhatsApp()
    {
        for (Chat* chat : chats)
        {
            delete chat;
        }
    }

    void signUp()
{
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

    if (password.length() < 6)
    {
        cout << "Password must be at least 6 characters long." << endl;
        return;
    }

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
    string username;

    cout << "Enter username: ";
    cin >> username;

    if (findUserIndex(username) == -1)
    {
        cout << "User not found." << endl;
        return;
    }

    if (username == getCurrentUsername())
    {
        cout << "You cannot chat with yourself." << endl;
        return;
    }

    if (privateChatExists(getCurrentUsername(), username))
    {
        cout << "Private chat already exists." << endl;
        return;
    }

    PrivateChat* newChat = new PrivateChat(getCurrentUsername(), username);

    chats.push_back(newChat);

    cout << "Private chat created successfully." << endl;
}

    void createGroup()
    {
        // TODO: Implement group creation
        string groupName;
        int n;

        cout << "Enter group name: ";
        cin.ignore();
        getline(cin, groupName);
        if (groupName.empty())
{
    cout << "Group name cannot be empty." << endl;
    return;
}

        cout << "Enter number of participants: ";
        cin >> n;
        if (n < 1)
{
    cout << "Group must have at least 2 participants." << endl;
    return;
}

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
void sendMessage()
{
    if (chats.empty())
    {
        cout << "No chats available." << endl;
        return;
    }

    cout << "\nChats:\n";

    for (int i = 0; i < (int)chats.size(); i++)
    {
        cout << i + 1 << ". Chat " << i + 1 << endl;
    }

    int choice;

    cout << "Choose chat: ";
    cin >> choice;

    if (choice < 1 || choice > (int)chats.size())
    {
        cout << "Invalid chat choice." << endl;
        return;
    }

    string content;

    cout << "Enter message: ";
    cin.ignore();
    getline(cin, content);

    if (content.empty())
    {
        cout << "Message cannot be empty." << endl;
        return;
    }

    Message msg(getCurrentUsername(), content);
    msg.addEmoji(":)");
    msg.addEmoji(":(");
    msg.addEmoji(":D");
    msg.addEmoji("<3");
    msg.addEmoji(":thumbsup:");

    chats[choice - 1]->addMessage(msg);



    cout << "Message sent successfully." << endl;
}
void exportChat()
{
    if (chats.empty())
    {
        cout << "No chats available." << endl;
        return;
    }

    cout << "\nChats:\n";

    for (int i = 0; i < (int)chats.size(); i++)
    {
        cout << i + 1 << ". Chat " << i + 1 << endl;
    }

    int choice;

    cout << "Choose chat: ";
    cin >> choice;

    if (choice < 1 || choice > (int)chats.size())
    {
        cout << "Invalid chat choice." << endl;
        return;
    }

    string filename;

    cout << "Enter file name: ";
    cin >> filename;

    chats[choice - 1]->exportToFile(filename);

    cout << "Chat exported successfully." << endl;
}
    void viewChats() const
    {
        // TODO: Implement chat viewing
        if (chats.empty())
        {
            cout << "No chats available.\n";
            return;
        }

        cout << "\nChats\n";;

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
                cout << "\n1. Start Private Chat"
                     << "\n2. Create Group"
                     << "\n3. Send Message"
                     << "\n4. View Chats"
                     << "\n5. Export Chat"
                     << "\n6. Logout"
                     << "\nChoice: ";
                int choice;
                cin >> choice;

               if (choice == 1)
                 startPrivateChat();

            else if (choice == 2)
                 createGroup();

            else if (choice == 3)
                 sendMessage();

            else if (choice == 4)
                 viewChats();

            else if (choice == 5)
                exportChat();

            else if (choice == 6)
               logout();

            else
            cout << "Invalid choice." << endl;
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
