#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <ctime>
using namespace std;

// ======================================================================
//  Utility helpers
// ======================================================================

// Returns the current local time as a readable string without the trailing newline.
string currentTimestamp()
{
    time_t now = time(nullptr);
    char buffer[26];
#ifdef _WIN32
    ctime_s(buffer, sizeof(buffer), &now);
#else
    ctime_r(&now, buffer);
#endif
    string result = buffer;
    if (!result.empty() && result.back() == '\n')
    {
        result.pop_back();
    }
    return result;
}

// Removes leading and trailing whitespace from a string.
string trim(const string& text)
{
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos)
    {
        return "";
    }
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

// Prompts the user and returns one trimmed line of input.
string readLine(const string& prompt)
{
    cout << prompt;
    string line;
    getline(cin, line);
    return trim(line);
}

// Keeps asking until the user enters a valid integer.
int getValidIntInput(const string& prompt)
{
    int choice;
    while (true)
    {
        cout << prompt;
        if (cin >> choice)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
        if (cin.eof())
        {
            cout << "\nInput closed. Exiting.\n";
            exit(0);
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a valid integer.\n";
    }
}

// Checks that a password has 8+ characters with upper, lower and digit.
bool isStrongPassword(const string& password)
{
    bool hasUpper = false, hasLower = false, hasDigit = false;
    for (char c : password)
    {
        if (isupper(static_cast<unsigned char>(c))) hasUpper = true;
        if (islower(static_cast<unsigned char>(c))) hasLower = true;
        if (isdigit(static_cast<unsigned char>(c))) hasDigit = true;
    }
    return password.length() >= 8 && hasUpper && hasLower && hasDigit;
}

// Checks that a username is 3-20 characters of letters, digits or underscores.
bool isValidUsername(const string& username)
{
    if (username.length() < 3 || username.length() > 20)
    {
        return false;
    }
    for (char c : username)
    {
        if (!isalnum(static_cast<unsigned char>(c)) && c != '_')
        {
            return false;
        }
    }
    return true;
}

// Repeats the prompt until the user enters a password that meets the rules.
string readStrongPassword(const string& prompt)
{
    while (true)
    {
        string password = readLine(prompt);
        if (isStrongPassword(password))
        {
            return password;
        }
        cout << "Password does not meet strength requirements. Try again.\n";
    }
}

// ======================================================================
//  Data structures
// ======================================================================

// Generic linked-list stack (LIFO).
template <typename T>
class Stack
{
private:
    struct Node
    {
        T data;
        Node* next;

        explicit Node(const T& value) : data(value), next(nullptr) {}
    };
    Node* top;
    int size;

public:
    Stack() : top(nullptr), size(0) {}
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    // Frees every remaining node.
    ~Stack()
    {
        clear();
    }

    // Adds a value on top of the stack.
    void push(const T& value)
    {
        Node* newNode = new Node(value);
        newNode->next = top;
        top = newNode;
        size++;
    }

    // Removes and returns the top value; throws if the stack is empty.
    T pop()
    {
        if (isEmpty())
        {
            throw underflow_error("Stack underflow");
        }
        Node* temp = top;
        T value = temp->data;
        top = top->next;
        delete temp;
        size--;
        return value;
    }

    // Returns the top value without removing it; throws if the stack is empty.
    T peek() const
    {
        if (isEmpty())
        {
            throw underflow_error("Stack is empty");
        }
        return top->data;
    }

    // Returns true when the stack holds no elements.
    bool isEmpty() const
    {
        return top == nullptr;
    }

    // Returns the number of stored elements.
    int getSize() const
    {
        return size;
    }

    // Removes every element.
    void clear()
    {
        while (!isEmpty())
        {
            pop();
        }
    }

    // Copies the contents into a vector, top element first, without modifying the stack.
    vector<T> toVector() const
    {
        vector<T> items;
        for (Node* current = top; current != nullptr; current = current->next)
        {
            items.push_back(current->data);
        }
        return items;
    }
};

// Generic linked-list queue (FIFO).
template <typename T>
class Queue
{
private:
    struct Node
    {
        T data;
        Node* next;

        explicit Node(const T& value) : data(value), next(nullptr) {}
    };
    Node* front;
    Node* rear;
    int size;

public:
    Queue() : front(nullptr), rear(nullptr), size(0) {}
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    // Frees every remaining node.
    ~Queue()
    {
        clear();
    }

    // Adds a value at the back of the queue.
    void enqueue(const T& value)
    {
        Node* newNode = new Node(value);
        if (isEmpty())
        {
            front = rear = newNode;
        }
        else
        {
            rear->next = newNode;
            rear = newNode;
        }
        size++;
    }

    // Removes and returns the front value; throws if the queue is empty.
    T dequeue()
    {
        if (isEmpty())
        {
            throw underflow_error("Queue underflow");
        }
        Node* temp = front;
        T value = temp->data;
        front = front->next;
        if (!front)
        {
            rear = nullptr;
        }
        delete temp;
        size--;
        return value;
    }

    // Returns the front value without removing it; throws if the queue is empty.
    T peek() const
    {
        if (isEmpty())
        {
            throw underflow_error("Queue is empty");
        }
        return front->data;
    }

    // Returns true when the queue holds no elements.
    bool isEmpty() const
    {
        return front == nullptr;
    }

    // Returns the number of stored elements.
    int getSize() const
    {
        return size;
    }

    // Removes every element.
    void clear()
    {
        while (!isEmpty())
        {
            dequeue();
        }
    }

    // Copies the contents into a vector, front element first, without modifying the queue.
    vector<T> toVector() const
    {
        vector<T> items;
        for (Node* current = front; current != nullptr; current = current->next)
        {
            items.push_back(current->data);
        }
        return items;
    }
};

// Binary search tree that keeps usernames sorted for fast lookup and prefix search.
class BST
{
private:
    struct Node
    {
        string username;
        Node* left;
        Node* right;

        explicit Node(const string& username) : username(username), left(nullptr), right(nullptr) {}
    };

    Node* root;

    // Recursively inserts a username, ignoring duplicates.
    Node* insert(Node* node, const string& username)
    {
        if (!node)
        {
            return new Node(username);
        }
        if (username < node->username)
        {
            node->left = insert(node->left, username);
        }
        else if (username > node->username)
        {
            node->right = insert(node->right, username);
        }
        return node;
    }

    // Recursively deletes a username using the in-order successor for two-child nodes.
    Node* remove(Node* node, const string& username)
    {
        if (!node)
        {
            return nullptr;
        }
        if (username < node->username)
        {
            node->left = remove(node->left, username);
        }
        else if (username > node->username)
        {
            node->right = remove(node->right, username);
        }
        else
        {
            if (!node->left)
            {
                Node* child = node->right;
                delete node;
                return child;
            }
            if (!node->right)
            {
                Node* child = node->left;
                delete node;
                return child;
            }
            Node* successor = node->right;
            while (successor->left)
            {
                successor = successor->left;
            }
            node->username = successor->username;
            node->right = remove(node->right, successor->username);
        }
        return node;
    }

    // Recursively searches for a username.
    bool search(Node* node, const string& username) const
    {
        if (!node)
        {
            return false;
        }
        if (username == node->username)
        {
            return true;
        }
        return username < node->username ? search(node->left, username) : search(node->right, username);
    }

    // Collects usernames in sorted order.
    void inorder(Node* node, vector<string>& result) const
    {
        if (!node)
        {
            return;
        }
        inorder(node->left, result);
        result.push_back(node->username);
        inorder(node->right, result);
    }

    // Recursively frees the whole tree.
    void clear(Node* node)
    {
        if (!node)
        {
            return;
        }
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    // Frees all nodes.
    ~BST()
    {
        clear(root);
    }

    // Adds a username to the tree.
    void insert(const string& username)
    {
        root = insert(root, username);
    }

    // Removes a username from the tree.
    void remove(const string& username)
    {
        root = remove(root, username);
    }

    // Returns true if the username exists.
    bool search(const string& username) const
    {
        return search(root, username);
    }

    // Returns all usernames in alphabetical order.
    vector<string> getAllUsers() const
    {
        vector<string> result;
        inorder(root, result);
        return result;
    }

    // Returns all usernames that start with the given prefix.
    vector<string> findByPrefix(const string& prefix) const
    {
        vector<string> matches;
        for (const string& name : getAllUsers())
        {
            if (name.compare(0, prefix.size(), prefix) == 0)
            {
                matches.push_back(name);
            }
        }
        return matches;
    }
};

// ======================================================================
//  Domain models
// ======================================================================

enum class FriendStatus { Active, Blocked, Pending };

// Converts a friend status to display text.
string statusToString(FriendStatus status)
{
    switch (status)
    {
    case FriendStatus::Active:  return "active";
    case FriendStatus::Blocked: return "blocked";
    default:                    return "pending request";
    }
}

// A user post that can be liked and soft-deleted.
struct Post
{
    string author;
    string content;
    string dateTime;
    vector<string> likedBy;
    bool deleted;

    Post(const string& author, const string& content)
        : author(author), content(content), dateTime(currentTimestamp()), deleted(false) {
    }
};

// A single chat message stored in a conversation.
struct Message
{
    bool sentByMe;
    string content;
    string timestamp;

    Message(bool sentByMe, const string& content)
        : sentByMe(sentByMe), content(content), timestamp(currentTimestamp()) {
    }
};

// Prints a numbered list of posts with their like counts.
void printPostList(const vector<shared_ptr<Post>>& list, bool showAuthor)
{
    for (size_t i = 0; i < list.size(); i++)
    {
        cout << "\t" << (i + 1) << ". [" << list[i]->dateTime << "] ";
        if (showAuthor)
        {
            cout << list[i]->author << ": ";
        }
        cout << list[i]->content << "  (" << list[i]->likedBy.size() << " likes)\n";
    }
}

// Represents one account together with its posts, friends, messages and notifications.
class User
{
private:
    struct Friendship
    {
        string name;
        string relation;
        FriendStatus status;
    };

    string name, password, city, lastLogin;
    vector<shared_ptr<Post>> posts;
    vector<Friendship> friends;
    vector<string> followers;
    Stack<shared_ptr<Post>> ownFeed;
    Stack<shared_ptr<Post>> followerFeed;
    Queue<string> friendRequests;
    Queue<string> unreadMessages;
    Queue<string> notifications;
    map<string, unique_ptr<Stack<Message>>> conversations;

    // Finds a friendship entry by name, or nullptr if none exists.
    Friendship* findFriendship(const string& friendName)
    {
        for (auto& f : friends)
        {
            if (f.name == friendName)
            {
                return &f;
            }
        }
        return nullptr;
    }

    // Const overload of findFriendship.
    const Friendship* findFriendship(const string& friendName) const
    {
        for (const auto& f : friends)
        {
            if (f.name == friendName)
            {
                return &f;
            }
        }
        return nullptr;
    }

    // Returns (creating if needed) the message stack shared with one friend.
    Stack<Message>& conversationWith(const string& friendName)
    {
        auto& slot = conversations[friendName];
        if (!slot)
        {
            slot = make_unique<Stack<Message>>();
        }
        return *slot;
    }

public:
    User(const string& name, const string& password, const string& city)
        : name(name), password(password), city(city), lastLogin(currentTimestamp()) {
    }

    // ---- Account details ----

    // Returns the username.
    const string& getName() const { return name; }

    // Returns the city.
    const string& getCity() const { return city; }

    // Returns the time of the most recent login.
    const string& getLastLogin() const { return lastLogin; }

    // Updates the username.
    void setName(const string& newName) { name = newName; }

    // Updates the password.
    void setPassword(const string& newPassword) { password = newPassword; }

    // Updates the city.
    void setCity(const string& newCity) { city = newCity; }

    // Returns true if the given password matches.
    bool verifyPassword(const string& input) const { return input == password; }

    // Stores the new login time and returns the previous one.
    string recordLogin()
    {
        string previous = lastLogin;
        lastLogin = currentTimestamp();
        return previous;
    }

    // Prints the profile summary.
    void displayUserDetails() const
    {
        cout << "\tName: " << name << endl;
        cout << "\tCity: " << city << endl;
        cout << "\tLast Login: " << lastLogin << endl;
        cout << "\tPosts: " << posts.size() << " | Friends: " << getActiveFriendNames().size()
            << " | Followers: " << followers.size() << endl;
    }

    // Rewrites every stored reference to an old username after a rename.
    void applyRename(const string& oldName, const string& newName)
    {
        for (auto& f : friends)
        {
            if (f.name == oldName) f.name = newName;
        }
        replace(followers.begin(), followers.end(), oldName, newName);

        vector<string> pending = friendRequests.toVector();
        friendRequests.clear();
        for (auto& requester : pending)
        {
            friendRequests.enqueue(requester == oldName ? newName : requester);
        }

        auto it = conversations.find(oldName);
        if (it != conversations.end())
        {
            unique_ptr<Stack<Message>> moved = move(it->second);
            conversations.erase(it);
            conversations[newName] = move(moved);
        }

        for (auto& post : posts)
        {
            if (post->author == oldName) post->author = newName;
            replace(post->likedBy.begin(), post->likedBy.end(), oldName, newName);
        }
    }

    // ---- Friends ----

    // Adds a friend, or reactivates an existing entry.
    void addFriend(const string& friendName, const string& relation)
    {
        Friendship* existing = findFriendship(friendName);
        if (existing)
        {
            existing->status = FriendStatus::Active;
            return;
        }
        friends.push_back({ friendName, relation, FriendStatus::Active });
    }

    // Deletes a friendship entry; returns false if none exists.
    bool removeFriend(const string& friendName)
    {
        for (auto it = friends.begin(); it != friends.end(); ++it)
        {
            if (it->name == friendName)
            {
                friends.erase(it);
                return true;
            }
        }
        return false;
    }

    // Returns true if any friendship entry (any status) exists for this name.
    bool hasFriendship(const string& friendName) const
    {
        return findFriendship(friendName) != nullptr;
    }

    // Returns true if the name is an active friend.
    bool isFriend(const string& friendName) const
    {
        const Friendship* f = findFriendship(friendName);
        return f && f->status == FriendStatus::Active;
    }

    // Returns true if this user has blocked the given name.
    bool hasBlocked(const string& friendName) const
    {
        const Friendship* f = findFriendship(friendName);
        return f && f->status == FriendStatus::Blocked;
    }

    // Returns the stored status of a friendship, if the entry exists.
    bool getFriendStatus(const string& friendName, FriendStatus& status) const
    {
        const Friendship* f = findFriendship(friendName);
        if (!f) return false;
        status = f->status;
        return true;
    }

    // Changes the status of an existing friendship; returns false if not found.
    bool setFriendStatus(const string& friendName, FriendStatus status)
    {
        Friendship* f = findFriendship(friendName);
        if (!f) return false;
        f->status = status;
        return true;
    }

    // Changes the relation label (e.g. Family, Classmate); returns false if not found.
    bool setRelation(const string& friendName, const string& relation)
    {
        Friendship* f = findFriendship(friendName);
        if (!f) return false;
        f->relation = relation;
        return true;
    }

    // Returns the names of all active friends.
    vector<string> getActiveFriendNames() const
    {
        vector<string> names;
        for (const auto& f : friends)
        {
            if (f.status == FriendStatus::Active) names.push_back(f.name);
        }
        return names;
    }

    // Prints the full friend list with relation and status.
    void displayFriends() const
    {
        if (friends.empty())
        {
            cout << "No friends to display.\n";
            return;
        }
        cout << "Friend Relationships:\n";
        for (const auto& f : friends)
        {
            cout << "\tFriend: " << f.name << " | Relation: " << f.relation
                << " | Status: " << statusToString(f.status) << endl;
        }
    }

    // ---- Followers ----

    // Adds a follower; returns false if already following.
    bool addFollower(const string& followerName)
    {
        if (find(followers.begin(), followers.end(), followerName) != followers.end())
        {
            return false;
        }
        followers.push_back(followerName);
        return true;
    }

    // Removes a follower; returns false if not following.
    bool removeFollower(const string& followerName)
    {
        auto it = find(followers.begin(), followers.end(), followerName);
        if (it == followers.end()) return false;
        followers.erase(it);
        return true;
    }

    // Returns the list of follower usernames.
    const vector<string>& getFollowers() const { return followers; }

    // Prints all followers.
    void displayFollowers() const
    {
        if (followers.empty())
        {
            cout << "No followers to display.\n";
            return;
        }
        cout << "Your Followers:\n";
        for (const auto& follower : followers)
        {
            cout << "\t" << follower << endl;
        }
    }

    // ---- Friend requests ----

    // Queues an incoming friend request.
    void receiveFriendRequest(const string& fromName)
    {
        friendRequests.enqueue(fromName);
    }

    // Returns true if a request from this name is already waiting.
    bool hasRequestFrom(const string& fromName) const
    {
        vector<string> pending = friendRequests.toVector();
        return find(pending.begin(), pending.end(), fromName) != pending.end();
    }

    // Returns true if at least one request is waiting.
    bool hasPendingFriendRequests() const { return !friendRequests.isEmpty(); }

    // Returns how many requests are waiting.
    int pendingRequestCount() const { return friendRequests.getSize(); }

    // Removes and returns the oldest waiting request.
    string nextFriendRequest() { return friendRequests.dequeue(); }

    // ---- Posts ----

    // Creates a post, stores it and returns it for distribution to followers.
    shared_ptr<Post> createPost(const string& content)
    {
        shared_ptr<Post> post = make_shared<Post>(name, content);
        posts.push_back(post);
        ownFeed.push(post);
        return post;
    }

    // Deletes one of the user's own posts by list position; returns false if out of range.
    bool deletePost(size_t index)
    {
        if (index >= posts.size()) return false;
        posts[index]->deleted = true;
        posts.erase(posts.begin() + index);
        return true;
    }

    // Returns the user's posts in the order they were written.
    const vector<shared_ptr<Post>>& getPosts() const { return posts; }

    // Stores a follower's post in this user's feed.
    void receiveFollowerPost(const shared_ptr<Post>& post)
    {
        followerFeed.push(post);
    }

    // Returns the user's own non-deleted posts, newest first.
    vector<shared_ptr<Post>> visibleOwnFeed() const
    {
        vector<shared_ptr<Post>> visible;
        for (const auto& post : ownFeed.toVector())
        {
            if (!post->deleted) visible.push_back(post);
        }
        return visible;
    }

    // Returns non-deleted posts from followed users, newest first.
    vector<shared_ptr<Post>> visibleFollowerFeed() const
    {
        vector<shared_ptr<Post>> visible;
        for (const auto& post : followerFeed.toVector())
        {
            if (!post->deleted) visible.push_back(post);
        }
        return visible;
    }

    // Returns the total number of posts written.
    int getPostCount() const { return static_cast<int>(posts.size()); }

    // ---- Messages ----

    // Stores an incoming message and flags it as unread.
    void receiveMessage(const string& fromName, const string& content)
    {
        conversationWith(fromName).push(Message(false, content));
        unreadMessages.enqueue("From " + fromName + ": " + content);
    }

    // Stores a message this user has sent.
    void recordSentMessage(const string& toName, const string& content)
    {
        conversationWith(toName).push(Message(true, content));
    }

    // Returns how many unread messages are waiting.
    int unreadCount() const { return unreadMessages.getSize(); }

    // Shows and marks as read every unread message.
    void openInbox()
    {
        if (unreadMessages.isEmpty())
        {
            cout << "Inbox is empty.\n";
            return;
        }
        cout << "\t=== Inbox Messages ===\n";
        int count = 0;
        while (!unreadMessages.isEmpty())
        {
            cout << "\t" << ++count << ". " << unreadMessages.dequeue() << endl;
        }
    }

    // Prints the full chat history with one friend, oldest first.
    void displayConversation(const string& friendName) const
    {
        auto it = conversations.find(friendName);
        if (it == conversations.end())
        {
            cout << "No conversation with " << friendName << ".\n";
            return;
        }
        vector<Message> history = it->second->toVector();
        cout << "Conversation with " << friendName << ":\n";
        for (auto rit = history.rbegin(); rit != history.rend(); ++rit)
        {
            cout << "\t[" << rit->timestamp << "] " << (rit->sentByMe ? "You" : friendName)
                << ": " << rit->content << endl;
        }
    }

    // ---- Notifications ----

    // Adds a notification for this user.
    void notify(const string& text)
    {
        notifications.enqueue(text);
    }

    // Returns how many notifications are waiting.
    int notificationCount() const { return notifications.getSize(); }

    // Shows and clears all notifications.
    void displayNotifications()
    {
        if (notifications.isEmpty())
        {
            cout << "No notifications.\n";
            return;
        }
        cout << "Notifications:\n";
        while (!notifications.isEmpty())
        {
            cout << "\t- " << notifications.dequeue() << endl;
        }
    }
};

// Singly linked list that owns every user account.
class UserList
{
private:
    struct UserNode
    {
        User* user;
        UserNode* next;

        explicit UserNode(User* user) : user(user), next(nullptr) {}
    };

    UserNode* head;

public:
    UserList() : head(nullptr) {}
    UserList(const UserList&) = delete;
    UserList& operator=(const UserList&) = delete;

    // Deletes all nodes and the users they own.
    ~UserList()
    {
        while (head != nullptr)
        {
            UserNode* temp = head;
            head = head->next;
            delete temp->user;
            delete temp;
        }
    }

    // Adds a user at the front of the list.
    void insert(User* user)
    {
        UserNode* node = new UserNode(user);
        node->next = head;
        head = node;
    }

    // Finds a user by username, or returns nullptr.
    User* findUserByUsername(const string& username) const
    {
        for (UserNode* current = head; current != nullptr; current = current->next)
        {
            if (current->user->getName() == username)
            {
                return current->user;
            }
        }
        return nullptr;
    }

    // Returns every user in the list.
    vector<User*> all() const
    {
        vector<User*> result;
        for (UserNode* current = head; current != nullptr; current = current->next)
        {
            result.push_back(current->user);
        }
        return result;
    }
};

// Undirected friendship graph used for suggestions and connection paths.
class Graph
{
private:
    map<string, vector<string>> adjacency;

public:
    // Registers a new user as an isolated node.
    void addUser(const string& name)
    {
        adjacency[name];
    }

    // Returns true if two users are directly connected.
    bool hasEdge(const string& a, const string& b) const
    {
        auto it = adjacency.find(a);
        return it != adjacency.end() && find(it->second.begin(), it->second.end(), b) != it->second.end();
    }

    // Connects two users if they are not already connected.
    void addEdge(const string& a, const string& b)
    {
        if (hasEdge(a, b)) return;
        adjacency[a].push_back(b);
        adjacency[b].push_back(a);
    }

    // Disconnects two users.
    void removeEdge(const string& a, const string& b)
    {
        auto& listA = adjacency[a];
        auto& listB = adjacency[b];
        listA.erase(remove(listA.begin(), listA.end(), b), listA.end());
        listB.erase(remove(listB.begin(), listB.end(), a), listB.end());
    }

    // Renames a node and every edge pointing to it.
    void renameNode(const string& oldName, const string& newName)
    {
        vector<string> neighbours = move(adjacency[oldName]);
        adjacency.erase(oldName);
        adjacency[newName] = move(neighbours);
        for (auto& entry : adjacency)
        {
            replace(entry.second.begin(), entry.second.end(), oldName, newName);
        }
    }

    // Returns the names of friends shared by two users.
    vector<string> mutualFriends(const string& a, const string& b) const
    {
        vector<string> mutual;
        auto itA = adjacency.find(a);
        auto itB = adjacency.find(b);
        if (itA == adjacency.end() || itB == adjacency.end()) return mutual;
        for (const string& name : itA->second)
        {
            if (find(itB->second.begin(), itB->second.end(), name) != itB->second.end())
            {
                mutual.push_back(name);
            }
        }
        return mutual;
    }

    // Ranks friends-of-friends by how many mutual friends they share with the user.
    vector<pair<string, int>> suggestions(const string& user) const
    {
        map<string, int> counts;
        auto it = adjacency.find(user);
        if (it == adjacency.end()) return {};
        const vector<string>& direct = it->second;
        for (const string& friendName : direct)
        {
            auto fit = adjacency.find(friendName);
            if (fit == adjacency.end()) continue;
            for (const string& candidate : fit->second)
            {
                if (candidate != user && find(direct.begin(), direct.end(), candidate) == direct.end())
                {
                    counts[candidate]++;
                }
            }
        }
        vector<pair<string, int>> ranked(counts.begin(), counts.end());
        sort(ranked.begin(), ranked.end(), [](const pair<string, int>& x, const pair<string, int>& y)
            {
                if (x.second != y.second) return x.second > y.second;
                return x.first < y.first;
            });
        return ranked;
    }

    // Finds the shortest chain of friends between two users using BFS.
    vector<string> shortestPath(const string& from, const string& to) const
    {
        if (!adjacency.count(from) || !adjacency.count(to)) return {};
        map<string, string> parent;
        Queue<string> pending;
        parent[from] = "";
        pending.enqueue(from);
        while (!pending.isEmpty())
        {
            string current = pending.dequeue();
            if (current == to) break;
            for (const string& neighbour : adjacency.at(current))
            {
                if (!parent.count(neighbour))
                {
                    parent[neighbour] = current;
                    pending.enqueue(neighbour);
                }
            }
        }
        if (!parent.count(to)) return {};
        vector<string> path;
        for (string at = to; !at.empty(); at = parent[at])
        {
            path.push_back(at);
        }
        reverse(path.begin(), path.end());
        return path;
    }

    // Returns the total number of friendships in the network.
    int edgeCount() const
    {
        int total = 0;
        for (const auto& entry : adjacency)
        {
            total += static_cast<int>(entry.second.size());
        }
        return total / 2;
    }
};

// ======================================================================
//  Social network service (all cross-user operations live here)
// ======================================================================

class SocialNetwork
{
private:
    UserList users;
    BST usernames;
    Graph graph;

public:
    // Looks up a user by username.
    User* findUser(const string& username) const
    {
        return users.findUserByUsername(username);
    }

    // Creates a new account after validating the username.
    bool signup(const string& username, const string& password, const string& city)
    {
        if (!isValidUsername(username))
        {
            cout << "Username must be 3-20 characters (letters, digits, underscore).\n";
            return false;
        }
        if (usernames.search(username))
        {
            cout << "Username already exists. Please choose another.\n";
            return false;
        }
        users.insert(new User(username, password, city));
        usernames.insert(username);
        graph.addUser(username);
        return true;
    }

    // Verifies credentials and returns the logged-in user, or nullptr.
    User* login(const string& username, const string& password)
    {
        User* user = findUser(username);
        if (!user)
        {
            cout << "Username not found.\n";
            return nullptr;
        }
        if (!user->verifyPassword(password))
        {
            cout << "Incorrect password.\n";
            return nullptr;
        }
        string previous = user->recordLogin();
        cout << "Login successful. Previous login: " << previous << "\n";
        return user;
    }

    // Changes a username and updates every structure that references it.
    void renameUser(User& user, const string& newName)
    {
        if (!isValidUsername(newName))
        {
            cout << "Username must be 3-20 characters (letters, digits, underscore).\n";
            return;
        }
        if (usernames.search(newName))
        {
            cout << "Username already exists. Try another.\n";
            return;
        }
        string oldName = user.getName();
        for (User* u : users.all())
        {
            u->applyRename(oldName, newName);
        }
        user.setName(newName);
        usernames.remove(oldName);
        usernames.insert(newName);
        graph.renameNode(oldName, newName);
        cout << "Username updated successfully.\n";
    }

    // Sends a friend request after checking for duplicates and blocks.
    void sendFriendRequest(User& from, const string& toName)
    {
        User* target = findUser(toName);
        if (!target)
        {
            cout << "User not found.\n";
            return;
        }
        if (target == &from)
        {
            cout << "You cannot send a friend request to yourself.\n";
            return;
        }
        if (from.isFriend(toName))
        {
            cout << "You are already friends with " << toName << ".\n";
            return;
        }
        if (from.hasBlocked(toName) || target->hasBlocked(from.getName()))
        {
            cout << "Unable to send a request to this user.\n";
            return;
        }
        if (target->hasRequestFrom(from.getName()))
        {
            cout << "Friend request already sent.\n";
            return;
        }
        if (from.hasRequestFrom(toName))
        {
            cout << toName << " has already sent you a request. Accept it from your requests list.\n";
            return;
        }
        target->receiveFriendRequest(from.getName());
        target->notify("New friend request from " + from.getName());
        from.notify("Friend request sent to " + toName);
        cout << "Friend request sent to " << toName << ".\n";
    }

    // Accepts the oldest pending request and links both users as friends and followers.
    void acceptFriendRequest(User& user)
    {
        if (!user.hasPendingFriendRequests())
        {
            cout << "No friend requests to process.\n";
            return;
        }
        string requesterName = user.nextFriendRequest();
        User* requester = findUser(requesterName);
        if (!requester)
        {
            cout << "Request from " << requesterName << " is no longer valid.\n";
            return;
        }
        user.addFriend(requesterName, "Friend");
        requester->addFriend(user.getName(), "Friend");
        user.addFollower(requesterName);
        requester->addFollower(user.getName());
        graph.addEdge(user.getName(), requesterName);
        user.notify("You are now friends with " + requesterName);
        requester->notify(user.getName() + " accepted your friend request");
        cout << "Friend request from " << requesterName << " accepted.\n";
    }

    // Rejects the oldest pending request and informs the sender.
    void rejectFriendRequest(User& user)
    {
        if (!user.hasPendingFriendRequests())
        {
            cout << "No friend requests to reject.\n";
            return;
        }
        string requesterName = user.nextFriendRequest();
        User* requester = findUser(requesterName);
        if (requester)
        {
            requester->notify(user.getName() + " declined your friend request");
        }
        cout << "Friend request from " << requesterName << " rejected.\n";
    }

    // Removes an existing friendship from both sides.
    void unfriend(User& user, const string& friendName)
    {
        if (!user.hasFriendship(friendName))
        {
            cout << "Friend not found.\n";
            return;
        }
        user.removeFriend(friendName);
        user.removeFollower(friendName);
        graph.removeEdge(user.getName(), friendName);
        User* other = findUser(friendName);
        if (other)
        {
            other->removeFriend(user.getName());
            other->removeFollower(user.getName());
            other->notify(user.getName() + " removed you from their friends");
        }
        user.notify("You removed " + friendName + " from your friends");
        cout << friendName << " removed from your friends.\n";
    }

    // Changes a friend's status and keeps followers and the graph consistent.
    void updateFriendStatus(User& user, const string& friendName, FriendStatus newStatus)
    {
        FriendStatus oldStatus;
        if (!user.getFriendStatus(friendName, oldStatus))
        {
            cout << "Friend not found.\n";
            return;
        }
        User* other = findUser(friendName);
        if (!other)
        {
            cout << "Friend user not found in database.\n";
            return;
        }
        user.setFriendStatus(friendName, newStatus);

        if (newStatus == FriendStatus::Active)
        {
            if (oldStatus != FriendStatus::Active)
            {
                user.addFollower(friendName);
                other->addFollower(user.getName());
                graph.addEdge(user.getName(), friendName);
                user.notify("You are now friends with " + friendName);
                other->notify("Your friendship with " + user.getName() + " has been reactivated");
            }
        }
        else
        {
            user.removeFollower(friendName);
            other->removeFollower(user.getName());
            graph.removeEdge(user.getName(), friendName);
            user.notify(newStatus == FriendStatus::Blocked ? "You have blocked " + friendName
                : "You have set " + friendName + " to pending");
            other->notify("Your friend status with " + user.getName() + " has been updated");
        }
        cout << "Friend status updated successfully.\n";
    }

    // Follows another user so their posts reach the follower feed.
    void follow(User& user, const string& targetName)
    {
        User* target = findUser(targetName);
        if (!target || target == &user)
        {
            cout << (target ? "You cannot follow yourself.\n" : "User not found.\n");
            return;
        }
        if (target->hasBlocked(user.getName()) || user.hasBlocked(targetName))
        {
            cout << "Unable to follow this user.\n";
            return;
        }
        if (!target->addFollower(user.getName()))
        {
            cout << "You already follow " << targetName << ".\n";
            return;
        }
        target->notify(user.getName() + " started following you");
        cout << "You are now following " << targetName << ".\n";
    }

    // Stops following another user.
    void unfollow(User& user, const string& targetName)
    {
        User* target = findUser(targetName);
        if (!target)
        {
            cout << "User not found.\n";
            return;
        }
        if (!target->removeFollower(user.getName()))
        {
            cout << "You are not following " << targetName << ".\n";
            return;
        }
        cout << "You unfollowed " << targetName << ".\n";
    }

    // Publishes a post and pushes it to every follower's feed.
    void publishPost(User& author, const string& content)
    {
        if (content.empty())
        {
            cout << "Post cannot be empty.\n";
            return;
        }
        shared_ptr<Post> post = author.createPost(content);
        int delivered = 0;
        for (const string& followerName : author.getFollowers())
        {
            User* follower = findUser(followerName);
            if (follower)
            {
                follower->receiveFollowerPost(post);
                follower->notify("New post from " + author.getName());
                delivered++;
            }
        }
        cout << "Post added successfully! Delivered to " << delivered << " follower(s).\n";
    }

    // Likes a post once per user and notifies its author.
    void likePost(User& liker, const shared_ptr<Post>& post)
    {
        if (post->author == liker.getName())
        {
            cout << "You cannot like your own post.\n";
            return;
        }
        if (find(post->likedBy.begin(), post->likedBy.end(), liker.getName()) != post->likedBy.end())
        {
            cout << "You already liked this post.\n";
            return;
        }
        post->likedBy.push_back(liker.getName());
        User* author = findUser(post->author);
        if (author)
        {
            author->notify(liker.getName() + " liked your post");
        }
        cout << "Post liked.\n";
    }

    // Delivers a direct message between two active friends.
    void sendMessage(User& from, const string& toName, const string& content)
    {
        User* target = findUser(toName);
        if (!target)
        {
            cout << "User not found.\n";
            return;
        }
        if (content.empty())
        {
            cout << "Message cannot be empty.\n";
            return;
        }
        if (!from.isFriend(toName) || !target->isFriend(from.getName()))
        {
            cout << "You can only message active friends.\n";
            return;
        }
        from.recordSentMessage(toName, content);
        target->receiveMessage(from.getName(), content);
        target->notify("New message from " + from.getName());
        cout << "Message sent to " << toName << ".\n";
    }

    // Prints friend suggestions ranked by mutual friends.
    void suggestFriends(const User& user) const
    {
        vector<pair<string, int>> ranked = graph.suggestions(user.getName());
        cout << "Friend suggestions for " << user.getName() << ":\n";
        bool any = false;
        for (const auto& entry : ranked)
        {
            if (user.hasFriendship(entry.first)) continue;
            cout << "\t" << entry.first << " (" << entry.second << " mutual friend"
                << (entry.second == 1 ? "" : "s") << ")\n";
            any = true;
        }
        if (!any)
        {
            cout << "\tNo suggestions yet. Add more friends to get suggestions.\n";
        }
    }

    // Prints the mutual friends shared with another user.
    void showMutualFriends(const User& user, const string& otherName) const
    {
        if (!findUser(otherName))
        {
            cout << "User not found.\n";
            return;
        }
        vector<string> mutual = graph.mutualFriends(user.getName(), otherName);
        if (mutual.empty())
        {
            cout << "No mutual friends with " << otherName << ".\n";
            return;
        }
        cout << "Mutual friends with " << otherName << ":\n";
        for (const string& name : mutual)
        {
            cout << "\t" << name << endl;
        }
    }

    // Prints the shortest friendship chain between the user and another user.
    void showConnectionPath(const User& user, const string& targetName) const
    {
        if (!findUser(targetName))
        {
            cout << "User not found.\n";
            return;
        }
        vector<string> path = graph.shortestPath(user.getName(), targetName);
        if (path.empty())
        {
            cout << "No connection found between you and " << targetName << ".\n";
            return;
        }
        cout << "Connection path (" << path.size() - 1 << " degree(s) of separation):\n\t";
        for (size_t i = 0; i < path.size(); i++)
        {
            cout << path[i] << (i + 1 < path.size() ? " -> " : "\n");
        }
    }

    // Lists users whose names start with the given text.
    void searchUsers(const string& prefix) const
    {
        vector<string> matches = usernames.findByPrefix(prefix);
        if (matches.empty())
        {
            cout << "No users found starting with \"" << prefix << "\".\n";
            return;
        }
        cout << matches.size() << " user(s) found:\n";
        for (const string& name : matches)
        {
            User* u = findUser(name);
            cout << "\t" << name << " (" << u->getCity() << ")\n";
        }
    }

    // Prints overall network statistics.
    void displayStatistics() const
    {
        int totalPosts = 0;
        User* mostFollowed = nullptr;
        vector<User*> all = users.all();
        for (User* u : all)
        {
            totalPosts += u->getPostCount();
            if (!mostFollowed || u->getFollowers().size() > mostFollowed->getFollowers().size())
            {
                mostFollowed = u;
            }
        }
        cout << "Network Statistics:\n";
        cout << "\tRegistered users: " << all.size() << endl;
        cout << "\tTotal friendships: " << graph.edgeCount() << endl;
        cout << "\tTotal posts: " << totalPosts << endl;
        if (mostFollowed)
        {
            cout << "\tMost followed user: " << mostFollowed->getName() << " ("
                << mostFollowed->getFollowers().size() << " followers)\n";
        }
    }
};

// ======================================================================
//  Menus
// ======================================================================

// Handles username, password and city changes.
void editProfileMenu(SocialNetwork& network, User& user)
{
    int choice = getValidIntInput("\n\tEdit Profile\n\t1. Username\n\t2. Password\n\t3. City\n\tAny other integer to go back\n\tEnter your choice: ");
    switch (choice)
    {
    case 1:
        network.renameUser(user, readLine("Enter new username: "));
        break;
    case 2:
    {
        if (!user.verifyPassword(readLine("Enter current password: ")))
        {
            cout << "Incorrect password.\n";
            break;
        }
        user.setPassword(readStrongPassword("Enter new password (min 8 chars, must include uppercase, lowercase, and a number): "));
        cout << "Password updated successfully.\n";
        break;
    }
    case 3:
        user.setCity(readLine("Enter new city: "));
        cout << "City updated successfully.\n";
        break;
    }
}

// Handles adding, viewing and deleting the user's posts.
void postMenu(SocialNetwork& network, User& user)
{
    int choice = getValidIntInput("\n\tPost Center\n\t1. Add Post\n\t2. View My Posts\n\t3. Delete a Post\n\tAny other integer to go back\n\tEnter your choice: ");
    switch (choice)
    {
    case 1:
        network.publishPost(user, readLine("Enter post content: "));
        break;
    case 2:
        if (user.getPosts().empty())
        {
            cout << "No posts available.\n";
            break;
        }
        cout << "Posts by " << user.getName() << ":\n";
        printPostList(user.getPosts(), false);
        break;
    case 3:
    {
        if (user.getPosts().empty())
        {
            cout << "No posts to delete.\n";
            break;
        }
        printPostList(user.getPosts(), false);
        int number = getValidIntInput("Enter the post number to delete: ");
        if (number >= 1 && user.deletePost(static_cast<size_t>(number - 1)))
            cout << "Post deleted.\n";
        else
            cout << "Invalid post number.\n";
        break;
    }
    }
}

// Shows the follower feed and lets the user like a post from it.
void followerFeedMenu(SocialNetwork& network, User& user)
{
    vector<shared_ptr<Post>> feed = user.visibleFollowerFeed();
    if (feed.empty())
    {
        cout << "No posts from followers.\n";
        return;
    }
    cout << "Posts from followers (newest first):\n";
    printPostList(feed, true);
    int number = getValidIntInput("Enter a post number to like it (0 to go back): ");
    if (number >= 1 && number <= static_cast<int>(feed.size()))
    {
        network.likePost(user, feed[number - 1]);
    }
}

// Handles requests, friend list, status changes, followers and mutual friends.
void friendMenu(SocialNetwork& network, User& user)
{
    int choice = getValidIntInput(
        "\n\tFriend Management\n\t1. Send Friend Request\n\t2. View Friend Requests\n\t3. View Friends List\n"
        "\t4. Update Friend Status\n\t5. View Followers\n\t6. Remove Friend\n\t7. Follow User\n"
        "\t8. Unfollow User\n\t9. Mutual Friends\n\t10. Set Relation Label\n\tAny other integer to Back to Main Menu\n\tEnter your choice: ");

    switch (choice)
    {
    case 1:
        network.sendFriendRequest(user, readLine("Enter username to send friend request: "));
        break;
    case 2:
    {
        if (!user.hasPendingFriendRequests())
        {
            cout << "No pending friend requests.\n";
            break;
        }
        int reqChoice = getValidIntInput("1. Accept All\n2. Reject All\n3. Process Individually\nEnter choice: ");
        if (reqChoice == 1)
        {
            while (user.hasPendingFriendRequests()) network.acceptFriendRequest(user);
        }
        else if (reqChoice == 2)
        {
            while (user.hasPendingFriendRequests()) network.rejectFriendRequest(user);
        }
        else if (reqChoice == 3)
        {
            while (user.hasPendingFriendRequests())
            {
                int action = getValidIntInput("1. Accept\n2. Reject\n3. Stop Processing\n");
                if (action == 1) network.acceptFriendRequest(user);
                else if (action == 2) network.rejectFriendRequest(user);
                else break;
            }
        }
        break;
    }
    case 3:
        user.displayFriends();
        break;
    case 4:
    {
        string friendName = readLine("Enter friend's username: ");
        int statusChoice = getValidIntInput("Choose new status:\n1. Active\n2. Blocked\n3. Pending Request\n");
        if (statusChoice == 1) network.updateFriendStatus(user, friendName, FriendStatus::Active);
        else if (statusChoice == 2) network.updateFriendStatus(user, friendName, FriendStatus::Blocked);
        else if (statusChoice == 3) network.updateFriendStatus(user, friendName, FriendStatus::Pending);
        else cout << "Invalid choice.\n";
        break;
    }
    case 5:
        user.displayFollowers();
        break;
    case 6:
        network.unfriend(user, readLine("Enter friend's username to remove: "));
        break;
    case 7:
        network.follow(user, readLine("Enter username to follow: "));
        break;
    case 8:
        network.unfollow(user, readLine("Enter username to unfollow: "));
        break;
    case 9:
        network.showMutualFriends(user, readLine("Enter username to compare with: "));
        break;
    case 10:
    {
        string friendName = readLine("Enter friend's username: ");
        string relation = readLine("Enter relation (e.g. Family, Classmate, Close Friend): ");
        if (relation.empty()) cout << "Relation cannot be empty.\n";
        else if (user.setRelation(friendName, relation)) cout << "Relation updated.\n";
        else cout << "Friend not found.\n";
        break;
    }
    }
}

// Handles sending messages, the inbox and conversation history.
void messageMenu(SocialNetwork& network, User& user)
{
    int choice = getValidIntInput("\n\tMessage Center\n\t1. Send Message\n\t2. View Inbox\n\t3. View Conversation\n\tAny other integer to Back to Main Menu\n\tEnter your choice: ");
    switch (choice)
    {
    case 1:
    {
        string friendName = readLine("Enter friend's username: ");
        string message = readLine("Enter message: ");
        network.sendMessage(user, friendName, message);
        break;
    }
    case 2:
        user.openInbox();
        break;
    case 3:
        user.displayConversation(readLine("Enter friend's username: "));
        break;
    }
}

// Handles notifications, suggestions, connection paths and statistics.
void activityMenu(SocialNetwork& network, User& user)
{
    int choice = getValidIntInput("\n\tActivity Center\n\t1. View Notifications\n\t2. View Friend Suggestions\n\t3. Find Connection Path\n\t4. Network Statistics\n\tAny other integer to Back to Main Menu\n\tEnter your choice: ");
    switch (choice)
    {
    case 1:
        user.displayNotifications();
        break;
    case 2:
        network.suggestFriends(user);
        break;
    case 3:
        network.showConnectionPath(user, readLine("Enter target username: "));
        break;
    case 4:
        network.displayStatistics();
        break;
    }
}

// Runs the logged-in session until the user logs out.
void userSession(SocialNetwork& network, User& user)
{
    while (true)
    {
        cout << "\n\t   ===== CURRENT USER: '" << user.getName() << "' =====\n";
        cout << "\t   Notifications: " << user.notificationCount()
            << " | Unread messages: " << user.unreadCount()
            << " | Friend requests: " << user.pendingRequestCount() << "\n";
        cout << "\t\t1. Edit Profile\n";
        cout << "\t\t2. Post Center\n";
        cout << "\t\t3. View Newsfeed\n";
        cout << "\t\t4. View Follower Posts\n";
        cout << "\t\t5. Friend Management\n";
        cout << "\t\t6. Message Center\n";
        cout << "\t\t7. View Activity\n";
        cout << "\t\t8. Search Users\n";
        cout << "\t\t9. View Current User Details\n";
        cout << "\t\t10. Logout\n";

        int choice = getValidIntInput("\t\tEnter your choice: ");
        switch (choice)
        {
        case 1:
            editProfileMenu(network, user);
            break;
        case 2:
            postMenu(network, user);
            break;
        case 3:
        {
            vector<shared_ptr<Post>> feed = user.visibleOwnFeed();
            if (feed.empty())
            {
                cout << "No posts in your newsfeed.\n";
                break;
            }
            cout << "Your Newsfeed (newest first):\n";
            printPostList(feed, false);
            break;
        }
        case 4:
            followerFeedMenu(network, user);
            break;
        case 5:
            friendMenu(network, user);
            break;
        case 6:
            messageMenu(network, user);
            break;
        case 7:
            activityMenu(network, user);
            break;
        case 8:
            network.searchUsers(readLine("Enter username or prefix (blank for all users): "));
            break;
        case 9:
            user.displayUserDetails();
            cout << "\nAdditional Details:\n";
            if (user.getPosts().empty())
            {
                cout << "No posts available.\n";
            }
            else
            {
                cout << "Posts by " << user.getName() << ":\n";
                printPostList(user.getPosts(), false);
            }
            user.displayFriends();
            break;
        case 10:
            cout << "Logging out...\n";
            return;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    }
}

// Entry point: signup, login and exit menu.
int main()
{
    SocialNetwork network;

    while (true)
    {
        cout << "\n\t===== NUCES INSTAGRAM PLATFORM =====\n";
        cout << "\t\t1. Signup\n";
        cout << "\t\t2. Login\n";
        cout << "\t\t3. Exit\n";

        int choice = getValidIntInput("\t\tEnter your choice: ");
        switch (choice)
        {
        case 1:
        {
            string username = readLine("Enter username (3-20 letters, digits or _): ");
            if (network.findUser(username))
            {
                cout << "Username already exists. Please choose another.\n";
                break;
            }
            if (!isValidUsername(username))
            {
                cout << "Username must be 3-20 characters (letters, digits, underscore).\n";
                break;
            }
            string password = readStrongPassword("Enter password (min 8 chars {must include uppercase, lowercase, number}): ");
            string city = readLine("Enter city: ");
            if (network.signup(username, password, city))
            {
                cout << "Signup successful!\n";
            }
            break;
        }
        case 2:
        {
            string username = readLine("Enter username: ");
            string password = readLine("Enter password: ");
            User* user = network.login(username, password);
            if (user)
            {
                userSession(network, *user);
            }
            break;
        }
        case 3:
            cout << "Exiting the application...\n";
            return 0;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    }
}