#include "music_player.h"

#include <iomanip>
#include <iostream>

Player::Player() : current(nullptr), repeat(false) {}

Player::~Player() { delete current; }

void Player::announce_now_playing() const {
    std::cout << "Now playing: " << current->song_title << " ("
              << std::fixed << std::setprecision(2) << current->song_length
              << " min)\n";
}

void Player::like_song(const std::string& title, double length) {
    if (liked.add_liked(title, length))
        std::cout << "Added \"" << title << "\" to Liked Songs.\n";
    else
        std::cout << "\"" << title << "\" is already in Liked Songs.\n";
}

void Player::unlike_song(const std::string& title) {
    if (liked.remove_liked(title))
        std::cout << "Removed \"" << title << "\" from Liked Songs.\n";
    else
        std::cout << "\"" << title << "\" is not in Liked Songs.\n";
}

void Player::queue_song(const std::string& title, double length) {
    queue.add_to_queue(title, length);
    std::cout << "Queued \"" << title << "\" (position " << queue.get_size() << ").\n";
}

void Player::unqueue_song(const std::string& title) {
    if (queue.remove_from_queue(title))
        std::cout << "Removed \"" << title << "\" from the queue.\n";
    else
        std::cout << "\"" << title << "\" is not in the queue.\n";
}

void Player::play() {
    if (current) {                 // already have a song loaded: (re)start it
        announce_now_playing();
        return;
    }
    current = queue.dequeue();
    if (!current) {
        std::cout << "The queue is empty. Queue a song first.\n";
        return;
    }
    announce_now_playing();
}

void Player::next() {
    if (!current) {                // nothing playing yet: same as play
        play();
        return;
    }

    if (repeat) {                  // repeat on: replay the current song
        std::cout << "(Repeat is on) ";
        announce_now_playing();
        return;
    }

    Song* upcoming = queue.dequeue();
    delete current;
    current = upcoming;

    if (current)
        announce_now_playing();
    else
        std::cout << "End of queue. Playback stopped.\n";
}

void Player::toggle_repeat() {
    repeat = !repeat;
    std::cout << "Repeat is now " << (repeat ? "ON" : "OFF") << ".\n";
}

void Player::shuffle_queue() {
    if (queue.get_size() < 2) {
        std::cout << "Need at least 2 songs in the queue to shuffle.\n";
        return;
    }
    queue.shuffle();
    std::cout << "Queue shuffled.\n";
}

void Player::show_status() const {
    std::cout << "\n========== STATUS ==========\n";
    if (current) {
        std::cout << "Now playing: " << current->song_title << " ("
                  << std::fixed << std::setprecision(2) << current->song_length
                  << " min)\n";
    } else {
        std::cout << "Now playing: (nothing)\n";
    }
    std::cout << "Repeat: " << (repeat ? "ON" : "OFF") << "\n";

    std::cout << "\nUp next (" << queue.get_size() << "):\n";
    queue.display();

    std::cout << "\nLiked songs (" << liked.get_size() << "):\n";
    liked.display();
    std::cout << "============================\n";
}
