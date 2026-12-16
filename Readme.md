# Music Playlist Manager

## 1. Assignment Overview

In this assignment, you will implement a **Music Playlist Manager** using a **Doubly Linked List** in C++.

The program manages a playlist of songs and allows users to:

- Add and insert songs.
- Remove and search for songs.
- Navigate to the next and previous songs.
- Display the playlist in forward and reverse order.
- Track the currently playing song.

You must implement all required functions inside `main.cpp`.

## 2. Code Structure

The starter code contains two classes:

### A. DoublyLinkedList

This class is responsible for storing and managing songs.

Each node contains:

- `title`: The song title.
- `artist`: The artist name.
- `next`: Pointer to the next node.
- `prev`: Pointer to the previous node.

You must implement the following functions:

| Function | Required Behavior |
|---|---|
| `DoublyLinkedList()` | Initialize an empty list. |
| `~DoublyLinkedList()` | Release all dynamically allocated nodes. |
| `addSong(string title, string artist)` | Add a song at the end of the list. |
| `insertSong(int position, string title, string artist)` | Insert a song at the specified position. |
| `removeSong(string title)` | Remove the first song matching the given title. |
| `searchSong(string title)` | Return `true` if the song exists; otherwise, return `false`. |
| `findSong(string title)` | Return a pointer to the first matching node; otherwise, return `nullptr`. |
| `getHead()` | Return the head pointer. |
| `displayForward()` | Display all songs from the first to the last. |
| `displayBackward()` | Display all songs from the last to the first. |
| `clear()` | Delete all nodes and reset the list to an empty state. |

### B. MusicPlaylist

This class uses a `DoublyLinkedList` object to manage the songs and keeps track of the currently playing song.

It contains:

- `songs`: A `DoublyLinkedList` object.
- `currentSong`: Pointer to the currently playing song.

You must implement the following functions:

| Function | Required Behavior |
|---|---|
| `MusicPlaylist()` | Initialize an empty playlist with no current song. |
| `addSong(string title, string artist)` | Add a song. If the playlist was empty, make the new song the current song. |
| `insertSong(int position, string title, string artist)` | Insert a song at the specified position. If the playlist was empty, make the inserted song the current song. |
| `removeSong(string title)` | Remove the first matching song and update the current song if necessary. |
| `playNext()` | Move to the next song if one exists. |
| `playPrevious()` | Move to the previous song if one exists. |
| `getCurrentSong()` | Return the title of the current song, or an empty string if no song is selected. |
| `displayPlaylist()` | Display the playlist in forward order. |
| `displayPlaylistReverse()` | Display the playlist in reverse order. |
| `searchSong(string title)` | Return `true` if the song exists; otherwise, return `false`. |
| `clearPlaylist()` | Remove all songs and reset the current song pointer. |

**Important:** The function names, parameters, and return types are already defined in `main.cpp`. Follow the provided function signatures exactly. Do not change them.

## 3. Required Behavior

### Adding Songs

- `addSong()` adds the new song at the end of the playlist.
- The first song added to an empty playlist becomes the current song.
- Adding more songs does not change the current song.

### Inserting Songs

- Positions are **1-based**.
- Position `1` inserts at the beginning.
- Position `size + 1` inserts at the end.
- Invalid positions must return `false` without modifying the list.
- A successful insertion must return `true`.
- If the playlist was empty, the inserted song becomes the current song.
- Inserting into a non-empty playlist does not change the current song.

### Removing Songs

- Remove only the **first occurrence** of the specified song title.
- If the song does not exist, return `false`.
- If the removed song is the current song:
  - Move `currentSong` to the next song if one exists.
  - Otherwise, move it to the previous song if one exists.
  - If the playlist becomes empty, set `currentSong` to `nullptr`.
- If the removed song is not the current song, keep `currentSong` unchanged.

**Important:** Update `currentSong` before deleting the node it points to. Do not access the node's `next` or `prev` pointers after deleting it. Otherwise, you may create a dangling pointer and cause a program crash.

### Song Navigation

- `playNext()` moves to the next song if one exists.
- `playPrevious()` moves to the previous song if one exists.
- If there is no next or previous song, the current song remains unchanged.
- Navigation is not circular. Moving forward from the last song or backward from the first song does nothing.

### Current Song

- `getCurrentSong()` returns the title of the currently selected song.
- If the playlist is empty or there is no current song, return an empty string (`""`).

### Searching

- `searchSong()` returns `true` if a matching song exists; otherwise, it returns `false`.
- `findSong()` returns a pointer to the first matching node or `nullptr` if no match exists.
- Song titles are compared using an exact, case-sensitive match. For example, `"Song A"` and `"song a"` are considered different titles.

### Displaying the Playlist

Both `displayForward()` and `displayBackward()` must display each song on a separate line using this exact format:

```text
Title - Artist
```

- `displayForward()` displays songs from the first song to the last.
- `displayBackward()` displays songs from the last song to the first.
- If the list is empty, both functions print nothing.

## 4. Usage Examples

The following examples demonstrate how to use the `MusicPlaylist` class.

You can write these examples inside `main()` after implementing the required functions. They are examples of using the classes, not implementations of the required functions.

### Example 1: Adding and Displaying Songs

**Code:**

```cpp
int main() {
    MusicPlaylist playlist;

    playlist.addSong("Song A", "Artist A");
    playlist.addSong("Song B", "Artist B");
    playlist.addSong("Song C", "Artist C");

    cout << "My Playlist:" << endl;
    playlist.displayPlaylist();

    cout << "\nCurrent Song: "
         << playlist.getCurrentSong() << endl;

    return 0;
}
```

**Expected Output:**

```text
My Playlist:
Song A - Artist A
Song B - Artist B
Song C - Artist C

Current Song: Song A
```

**Explanation:**

- Three songs are added to the playlist.
- The songs are displayed in their insertion order.
- The first song becomes the current song.

### Example 2: Playing Next and Previous Songs

**Code:**

```cpp
int main() {
    MusicPlaylist playlist;

    playlist.addSong("Song A", "Artist A");
    playlist.addSong("Song B", "Artist B");
    playlist.addSong("Song C", "Artist C");

    cout << "Current Song: "
         << playlist.getCurrentSong() << endl;

    playlist.playNext();

    cout << "After playNext(): "
         << playlist.getCurrentSong() << endl;

    playlist.playNext();

    cout << "After playNext(): "
         << playlist.getCurrentSong() << endl;

    playlist.playPrevious();

    cout << "After playPrevious(): "
         << playlist.getCurrentSong() << endl;

    return 0;
}
```

**Expected Output:**

```text
Current Song: Song A
After playNext(): Song B
After playNext(): Song C
After playPrevious(): Song B
```

**Explanation:**

- The first song is selected automatically.
- Each `playNext()` call moves to the next song.
- `playPrevious()` moves back to the previous song.

### Example 3: Inserting Songs

**Code:**

```cpp
int main() {
    MusicPlaylist playlist;

    playlist.addSong("Song A", "Artist A");
    playlist.addSong("Song C", "Artist C");

    if (playlist.insertSong(2, "Song B", "Artist B")) {
        cout << "Song inserted successfully." << endl;
    } else {
        cout << "Invalid position." << endl;
    }

    cout << "\nUpdated Playlist:" << endl;
    playlist.displayPlaylist();

    cout << "\nCurrent Song: "
         << playlist.getCurrentSong() << endl;

    return 0;
}
```

**Expected Output:**

```text
Song inserted successfully.

Updated Playlist:
Song A - Artist A
Song B - Artist B
Song C - Artist C

Current Song: Song A
```

**Explanation:**

- `Song B` is inserted at position `2`.
- The playlist order is updated.
- The current song remains unchanged.

### Example 4: Searching and Removing Songs

**Code:**

```cpp
int main() {
    MusicPlaylist playlist;

    playlist.addSong("Song A", "Artist A");
    playlist.addSong("Song B", "Artist B");
    playlist.addSong("Song C", "Artist C");

    if (playlist.searchSong("Song B")) {
        cout << "Song B found." << endl;
    } else {
        cout << "Song B not found." << endl;
    }

    if (playlist.removeSong("Song B")) {
        cout << "Song B removed." << endl;
    } else {
        cout << "Song B not found." << endl;
    }

    cout << "\nUpdated Playlist:" << endl;
    playlist.displayPlaylist();

    return 0;
}
```

**Expected Output:**

```text
Song B found.
Song B removed.

Updated Playlist:
Song A - Artist A
Song C - Artist C
```

**Explanation:**

- The program searches for `Song B`.
- The song is found and removed.
- The remaining songs are displayed.

### Example 5: Removing the Current Song

**Code:**

```cpp
int main() {
    MusicPlaylist playlist;

    playlist.addSong("Song A", "Artist A");
    playlist.addSong("Song B", "Artist B");
    playlist.addSong("Song C", "Artist C");

    playlist.playNext();

    cout << "Current Song: "
         << playlist.getCurrentSong() << endl;

    playlist.removeSong("Song B");

    cout << "After removing current song: "
         << playlist.getCurrentSong() << endl;

    return 0;
}
```

**Expected Output:**

```text
Current Song: Song B
After removing current song: Song C
```

**Explanation:**

- `Song B` becomes the current song.
- When it is removed, the current song moves to the next song, `Song C`.

### Example 6: Displaying the Playlist in Reverse Order

**Code:**

```cpp
int main() {
    MusicPlaylist playlist;

    playlist.addSong("Song A", "Artist A");
    playlist.addSong("Song B", "Artist B");
    playlist.addSong("Song C", "Artist C");

    cout << "Forward Playlist:" << endl;
    playlist.displayPlaylist();

    cout << "\nReverse Playlist:" << endl;
    playlist.displayPlaylistReverse();

    return 0;
}
```

**Expected Output:**

```text
Forward Playlist:
Song A - Artist A
Song B - Artist B
Song C - Artist C

Reverse Playlist:
Song C - Artist C
Song B - Artist B
Song A - Artist A
```

### Example 7: Clearing the Playlist

**Code:**

```cpp
int main() {
    MusicPlaylist playlist;

    playlist.addSong("Song A", "Artist A");
    playlist.addSong("Song B", "Artist B");

    playlist.clearPlaylist();

    cout << "Current Song: ["
         << playlist.getCurrentSong() << "]" << endl;

    cout << "Playlist after clearing:" << endl;
    playlist.displayPlaylist();

    return 0;
}
```

**Expected Output:**

```text
Current Song: []
Playlist after clearing:
```

**Explanation:**

- All songs are removed.
- The current song is reset.
- The playlist becomes empty and can be used again.

## 5. Important Restrictions

- Implement the Doubly Linked List yourself.
- Do not use STL containers such as `vector`, `list`, `deque`, or `forward_list`.
- Use dynamic memory allocation (`new`) and release allocated memory (`delete`) correctly.
- Maintain the correct `next` and `prev` pointers after every insertion and deletion.
- Do not change class names, function names, parameters, or return types.
- Do not modify the `#ifndef UNIT_TEST` section in the starter code.

## 6. Testing Your Code

Make sure to test your implementation with different cases, including:

- Adding multiple songs.
- Inserting at the beginning, middle, and end.
- Inserting at invalid positions.
- Removing the first, last, and middle songs.
- Removing a song that does not exist.
- Searching for existing and non-existing songs.
- Searching with different letter cases.
- Navigating forward and backward.
- Navigating beyond the first and last songs.
- Removing the currently playing song.
- Removing the last remaining song.
- Displaying an empty playlist.
- Clearing the playlist and using it again.

