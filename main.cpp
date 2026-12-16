
#include <iostream>
#include <string>
using namespace std;

// ==========================================
// 1. Stack Implementation
// ==========================================

class Stack
{
private:
    static const int MAX_SIZE = 100;
    int top;
    string arr[MAX_SIZE];

public:
    Stack()
    {
        top = -1;
    }

    void push(string value)
    {
        if (isFull())
        {
            return;
        }
        ++top;
        arr[top] = value;
    }
    string pop()
    {
        if (isEmpty())
        {
            return "";
        }
        string value = arr[top];
        top--;
        return value;
    }
    string peek()
    {
        if (isEmpty())
        {
            return "";
        }
        return arr[top];
    }

    bool isEmpty()
    {
        return top == -1;
    }
    bool isFull()
    {
        return top == MAX_SIZE - 1;
    }
};

// ==========================================
// 2. Singly Linked List Implementation
// ==========================================

class LinkedList
{
private:
    struct Node
    {
        string data;
        Node *next;
    };

    Node *head;
    Node *tail;

public:
    LinkedList()
    {
        head = NULL;
        tail = NULL;
    }
    ~LinkedList()
    {
        clear();
    }

    void insertAtEnd(string value)
    {
        Node *newnode = new Node;
        newnode->data = value;
        newnode->next = NULL;

        if (head == NULL)
        {
            head = newnode;
            tail = newnode;
        }
        else
        {
            tail->next = newnode;
            tail = newnode;
        }
    }
    bool search(string value)
    {
        Node *temp = head;

        while (temp != NULL)
        {
            if (temp->data == value)
            {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }
    void display()
    {
        Node *temp = head;

        while (temp != NULL)
        {
            cout << temp->data << endl;
            temp = temp->next;
        }
    
    }
    void clear()
    {
        Node *temp = head;

        while (temp != NULL)
        {
            Node *nextNode = temp->next;

            delete temp;

            temp = nextNode;
        }

        head = NULL;
        tail = NULL;
    }
};

// ==========================================
// 3. Browser Navigation System
// ==========================================

class Browser
{
private:
    Stack backstack;
    Stack forwardStack;
    LinkedList history;
    string currentpage;

public:
    Browser()
    {
        currentpage = "";
    }

    void visitPage(string url)
    {
        if (currentpage != "")
        {
            backstack.push(currentpage);
        }

         currentpage=url;

        while (!forwardStack.isEmpty())
        {
            forwardStack.pop();
        }

        history.insertAtEnd(url);
    }
    void goBack()
    {
        if (backstack.isEmpty())
        {
            return;
        }
        else
        {
            forwardStack.push(currentpage);
            currentpage = backstack.pop();
        }
    }
    void goForward()
    {
        if (forwardStack.isEmpty())
        {
            return;
        }
        else
        {
            backstack.push(currentpage);
            currentpage = forwardStack.pop();
        }
    }

    string getCurrentPage()
    {
        return currentpage;
    }

    void displayHistory()
    {
        history.display();
    }
   
    bool searchHistory(string url)
    {
        return history.search(url);
    }

    void clearHistory()
    {
        history.clear();

        while (!backstack.isEmpty())
        {
            backstack.pop();
        }

        while (!forwardStack.isEmpty())
        {
            forwardStack.pop();
        }

        currentpage = "";
    }
};

// ==========================================
// Main Function
// ==========================================

#ifndef UNIT_TEST
int main()
{

    Browser browser;

    browser.visitPage("google.com");
    browser.visitPage("youtube.com");
    browser.visitPage("github.com");

    browser.goBack();
    browser.goBack();

    browser.visitPage("stackoverflow.com");
   
    cout << "Current Page: " << browser.getCurrentPage() << endl;

    cout << "Browsing History: ";
    browser.displayHistory();

    cout << "Search Google: " << browser.searchHistory("google.com") << endl;

    return 0;
}
#endif
