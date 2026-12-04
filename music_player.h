#ifndef MUSIC_PLAYER_H
#define MUSIC_PLAYER_H

#include <string>

// ---------------------------------------------------------------------------
// Song: one node, used by both the Liked list and the Queue.
// ---------------------------------------------------------------------------
struct Song {
    std::string song_title;
    double song_length;      // minutes
    Song* next;
    Song* prev;

    Song(const std::string& title, double length)
        : song_title(title), song_length(length), next(nullptr), prev(nullptr) {}
};

// Case-insensitive title comparison (so "hello" matches "Hello").
bool same_title(const std::string& a, const std::string& b);

// ---------------------------------------------------------------------------
// Liked: doubly linked list of liked songs (no duplicates).
// Doubly linked => once a node is found, unlinking it is O(1).
// ---------------------------------------------------------------------------
class Liked {
public:
    Liked();
    ~Liked();
    Liked(const Liked&) = delete;
    Liked& operator=(const Liked&) = delete;

    bool add_liked(const std::string& title, double length);  // false if already liked
    bool remove_liked(const std::string& title);              // false if not found
    Song* find(const std::string& title) const;
    void display() const;

    int get_size() const;
    bool is_empty() const;

private:
    Song* head;
    Song* tail;
    int size;
};

// ---------------------------------------------------------------------------
// Queue: FIFO doubly linked list of upcoming songs.
// Doubly linked so a song in the middle can be removed in O(1) once found.
// ---------------------------------------------------------------------------
class Queue {
public:
    Queue();
    ~Queue();
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void add_to_queue(const std::string& title, double length);
    bool remove_from_queue(const std::string& title);  // removes first match
    Song* dequeue();   // detaches and returns the front node; caller must delete it
    void shuffle();    // Fisher-Yates

    int get_size() const;
    bool is_empty() const;
    void display() const;

private:
    Song* head;
    Song* tail;
    int size;
};

// ---------------------------------------------------------------------------
// Player: ties it all together.
// "Repeat" means: when Next is pressed, the current song plays again.
// ---------------------------------------------------------------------------
class Player {
public:
    Player();
    ~Player();
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    void like_song(const std::string& title, double length);
    void unlike_song(const std::string& title);
    void queue_song(const std::string& title, double length);
    void unqueue_song(const std::string& title);
    void play();
    void next();
    void toggle_repeat();
    void shuffle_queue();
    void show_status() const;

private:
    void announce_now_playing() const;

    Liked liked;
    Queue queue;
    Song* current;   // owned by Player (detached from the queue)
    bool repeat;
};

#endif
