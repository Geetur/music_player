#include "music_player.h"

#include <cctype>
#include <iomanip>
#include <iostream>

bool same_title(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (std::tolower(static_cast<unsigned char>(a[i])) !=
            std::tolower(static_cast<unsigned char>(b[i])))
            return false;
    }
    return true;
}

Liked::Liked() : head(nullptr), tail(nullptr), size(0) {}

Liked::~Liked() {
    while (head) {
        Song* temp = head;
        head = head->next;
        delete temp;
    }
}

bool Liked::add_liked(const std::string& title, double length) {
    if (find(title)) return false;           // already liked

    Song* node = new Song(title, length);
    if (!tail) {
        head = tail = node;
    } else {
        node->prev = tail;
        tail->next = node;
        tail = node;
    }
    ++size;
    return true;
}

bool Liked::remove_liked(const std::string& title) {
    Song* node = find(title);
    if (!node) return false;

    if (node->prev) node->prev->next = node->next; else head = node->next;
    if (node->next) node->next->prev = node->prev; else tail = node->prev;

    delete node;
    --size;
    return true;
}

Song* Liked::find(const std::string& title) const {
    for (Song* cur = head; cur; cur = cur->next) {
        if (same_title(cur->song_title, title)) return cur;
    }
    return nullptr;
}

void Liked::display() const {
    if (!head) {
        std::cout << "  (no liked songs)\n";
        return;
    }
    int i = 1;
    for (Song* cur = head; cur; cur = cur->next, ++i) {
        std::cout << "  " << i << ". " << cur->song_title << " ("
                  << std::fixed << std::setprecision(2) << cur->song_length
                  << " min)\n";
    }
}

int Liked::get_size() const { return size; }
bool Liked::is_empty() const { return size == 0; }
