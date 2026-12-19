# Mini Instagram – Social Media Platform in C++

## Project Overview

**Mini Instagram** is a console-based social media platform developed in C++ as part of a Data Structures Lab project. Inspired by Instagram's core social networking features, the application simulates a social media environment where users can create accounts, connect with friends, share posts, interact with other users, and communicate through direct messages.

The project focuses on the practical implementation of fundamental and advanced Data Structures, including Linked Lists, Stacks, Queues, Binary Search Trees (BST), and Graphs.

It demonstrates how different data structures can work together to manage users, friendships, newsfeeds, messaging, notifications, and social network connections efficiently.

## Features

- **User Authentication:** Create accounts and log in using unique usernames and passwords.
- **Profile Management:** Update usernames, passwords, and city information.
- **Username Validation:** Enforce username rules and password strength requirements.
- **Post Management:** Create, view, and delete personal posts with automatic timestamps.
- **Newsfeed:** View personal posts and posts shared by followed users.
- **Post Interaction:** Like posts and notify their authors.
- **Friend Management:** Send, accept, reject, and remove friend requests.
- **Friendship Status:** Manage relationships using Active, Blocked, and Pending statuses.
- **Follow System:** Follow and unfollow users to receive their posts in the newsfeed.
- **Friend Suggestions:** Recommend new connections based on mutual friends.
- **Mutual Friends:** Identify common friends between two users.
- **Connection Path:** Find the shortest friendship path between users using Breadth-First Search (BFS).
- **Direct Messaging:** Send messages between active friends and view conversation history.
- **Inbox Management:** Manage incoming messages using a queue-based system.
- **Notifications:** Receive notifications for friend requests, posts, likes, messages, and other activities.
- **User Search:** Search for users by username or username prefix.
- **Network Statistics:** Display registered users, total friendships, total posts, and the most followed user.
- **Timestamp Management:** Record timestamps for posts, messages, and user login activity.

## Data Structures Implemented

This project demonstrates the practical implementation of the following data structures:

| Data Structure | Application |
|---|---|
| Singly Linked List | Stores and manages user accounts. |
| Stack (Linked List Based) | Manages personal newsfeeds, follower feeds, and message conversations. |
| Queue (Linked List Based) | Handles friend requests, unread messages, and notifications. |
| Binary Search Tree (BST) | Stores usernames for efficient searching, insertion, deletion, and prefix-based lookup. |
| Graph (Adjacency List) | Represents friendship connections between users. |
| Breadth-First Search (BFS) | Finds the shortest connection path between two users. |
| Vectors | Stores posts, followers, friendships, and search results. |
| Maps | Maintains graph adjacency lists and user conversations. |

## Technologies Used

| Technology | Details |
|---|---|
| Programming Language | C++ |
| IDE | Microsoft Visual Studio |
| Standard | C++11 or later |
| Libraries | iostream, string, vector, map, memory, algorithm, limits, stdexcept, ctime |
| Platform | Windows / Cross-platform C++ environments |

## Key Algorithms

- **BST Insertion and Deletion:** Maintains usernames in a searchable binary search tree.
- **BST Search:** Searches for registered usernames.
- **Prefix Search:** Retrieves usernames beginning with a specified prefix.
- **BFS Traversal:** Finds the shortest friendship path between two users.
- **Friend Recommendation Algorithm:** Ranks potential friends according to the number of mutual friends.
- **Graph Operations:** Adds, removes, and updates friendship connections.
- **Sorting:** Ranks friend suggestions by mutual friend count.

## Object-Oriented Programming Concepts

The project also demonstrates several OOP concepts through its modular class design:

- Classes and Objects
- Encapsulation and Data Hiding
- Constructors and Destructors
- Templates and Generic Programming
- Dynamic Memory Allocation
- Pointers and Linked Structures
- Smart Pointers (`shared_ptr` and `unique_ptr`)
- Composition and Object Relationships
- Recursion
- Memory Management

## Project Architecture

The application is organized into the following major components:

| Component | Responsibility |
|---|---|
| `Stack` | Generic linked-list-based stack implementation. |
| `Queue` | Generic linked-list-based queue implementation. |
| `BST` | Username indexing and searching. |
| `User` | Manages individual user profiles, posts, friends, followers, messages, and notifications. |
| `UserList` | Maintains all registered user accounts using a singly linked list. |
| `Graph` | Manages social connections and graph-based operations. |
| `SocialNetwork` | Handles interactions and operations across the entire social network. |
| Menu Functions | Provide interactive interfaces for account management, posts, friends, messaging, and activities. |

## Learning Outcomes

Developing this project provided practical experience in implementing multiple data structures within a real-world-inspired application.

It strengthened understanding of linked structures, dynamic memory management, tree operations, graph representation, graph traversal algorithms, and the integration of different data structures to solve complex problems.

The project demonstrates how fundamental Data Structures concepts can be applied to build an interactive social networking system.

## Author

**Abdul Manan**

GitHub: [@abdulmanan-48](https://github.com/abdulmanan-48)

**Course:** Data Structures Lab

**Project:** Mini Instagram – Social Media Platform
