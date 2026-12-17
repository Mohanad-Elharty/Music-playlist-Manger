#include <iostream>
#include <string>
using namespace std;

struct Node
{
    string title;
    string artist;
    Node *next;
    Node *prev;
};

class DoublyLinkedList
{
private:
    Node *head;
    Node *tail;
    int size;

public:
    DoublyLinkedList()
    {
        tail = head = nullptr;
        size = 0;
    }

    ~DoublyLinkedList()
    {
        clear();
    }

    void addSong(string title, string artist)
    {
        Node *newnode = new Node;
        newnode->title = title;
        newnode->artist = artist;
        newnode->next = nullptr;
        newnode->prev = nullptr;

        if (head == nullptr)
        {
            head = tail = newnode;
        }
        else
        {
            tail->next = newnode;
            newnode->prev = tail;
            tail = newnode;
        }
        size++;
    }
    bool insertSong(int position, string title, string artist)
    {
        if (position < 1 || position > size + 1)
        {
            return false;
        }

        if (position == size + 1)
        {
            addSong(title, artist);
            return true;
        }

        Node *newNode = new Node;
        newNode->title = title;
        newNode->artist = artist;
        newNode->next = nullptr;
        newNode->prev = nullptr;

        if (position == 1)
        {
            newNode->next = head;

            if (head != nullptr)
            {
                head->prev = newNode;
            }
            else
            {
                tail = newNode;
            }

            head = newNode;
            size++;
            return true;
        }

        Node *current = head;
        for (int i = 1; i < position; i++)
        {
            current = current->next;
        }

        Node *previous = current->prev;

        newNode->next = current;
        newNode->prev = previous;
        previous->next = newNode;
        current->prev = newNode;

        size++;
        return true;
    }

    bool removeSong(string title)
    {
        Node *current = findSong(title);

        if (current == nullptr)
        {
            return false;
        }

        if (current->prev != nullptr)
        {
            current->prev->next = current->next;
        }
        else
        {
            head = current->next;
        }

        if (current->next != nullptr)
        {
            current->next->prev = current->prev;
        }
        else
        {
            tail = current->prev;
        }

        delete current;
        size--;

        if (size == 0)
        {
            head = nullptr;
            tail = nullptr;
        }

        return true;
    }

    bool searchSong(string title)
    {
        return findSong(title) != nullptr;
    }

    Node *findSong(string title)
    {
        Node *current = head;

        while (current != nullptr)
        {
            if (current->title == title)
            {
                return current;
            }

            current = current->next;
        }

        return nullptr;
    }

    Node *getHead()
    {
        return head;
    }

    void displayForward()
    {
        Node *current = head;

        while (current != nullptr)
        {
            cout << current->title << " - " << current->artist << endl;
            current = current->next;
        }
    }
    void displayBackward()
    {
        Node *current = tail;

        while (current != nullptr)
        {
            cout << current->title << " - " << current->artist << endl;
            current = current->prev;
        }
    }

    void clear()
    {
        Node *current = head;

        while (current != nullptr)
        {
            Node *nextNode = current->next;
            delete current;
            current = nextNode;
        }

        head = nullptr;
        tail = nullptr;
        size = 0;
    }
};

class MusicPlaylist
{
private:
    DoublyLinkedList songs;
    Node *currentSong;

public:
    MusicPlaylist()
    {
        currentSong = nullptr;
    }

    void addSong(string title, string artist)
    {
        songs.addSong(title, artist);

        if (currentSong == nullptr)
        {
            currentSong = songs.getHead();
        }
    }

    bool insertSong(int position, string title, string artist)
    {
        if (!songs.insertSong(position, title, artist))
        {
            return false;
        }

        if (currentSong == nullptr)
        {
            currentSong = songs.getHead();
        }

        return true;
    }

    bool removeSong(string title)
    {
        Node *nodeToRemove = songs.findSong(title);

        if (nodeToRemove == nullptr)
        {
            return false;
        }

        if (nodeToRemove == currentSong)
        {
            if (currentSong->next != nullptr)
            {
                currentSong = currentSong->next;
            }
            else
            {
                currentSong = currentSong->prev;
            }
        }

        songs.removeSong(title);
        return true;
    }

    void playNext()
    {
        if (currentSong != nullptr && currentSong->next != nullptr)
        {
            currentSong = currentSong->next;
        }
    }

    void playPrevious()
    {
        if (currentSong != nullptr && currentSong->prev != nullptr)
        {
            currentSong = currentSong->prev;
        }
    }

    string getCurrentSong()
    {
        if (currentSong == nullptr)
        {
            return "";
        }

        return currentSong->title;
    }

    void displayPlaylist()
    {
        songs.displayForward();
    }

    void displayPlaylistReverse()
    {
        songs.displayBackward();
    }

    bool searchSong(string title)
    {
        return songs.searchSong(title);
    }

    void clearPlaylist()
    {
        songs.clear();
        currentSong = nullptr;
    }
};

#ifndef UNIT_TEST
int main()
{
    MusicPlaylist playlist;

    playlist.addSong("Song A", "Artist A");
    playlist.addSong("Song B", "Artist B");
    playlist.addSong("Song C", "Artist C");

    cout << "Forward Playlist:" << endl;
    playlist.displayPlaylist();

    cout << "\nCurrent Song: " << playlist.getCurrentSong() << endl;

    playlist.playNext();
    cout << "After playNext(): " << playlist.getCurrentSong() << endl;

    playlist.playPrevious();
    cout << "After playPrevious(): " << playlist.getCurrentSong() << endl;

    cout << "\nReverse Playlist:" << endl;
    playlist.displayPlaylistReverse();

    return 0;
}
#endif
