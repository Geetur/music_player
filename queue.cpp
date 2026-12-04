#include "music_player.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

Queue::Queue() : head(nullptr), tail(nullptr), size(0) {}

Queue::~Queue() {
    while (head) {
        Song* temp = head;
        head = head->next;
        delete temp;
    }
}

void Queue::add_to_queue(const std::string& title, double length) {
    Song* node = new Song(title, length);
    if (!tail) {
        head = tail = node;
    } else {
        node->prev = tail;
        tail->next = node;
        tail = node;
    }
    ++size;
}

bool Queue::remove_from_queue(const std::string& title) {
    for (Song* cur = head; cur; cur = cur->next) {
        if (same_title(cur->song_title, title)) {
            if (cur->prev) cur->prev->next = cur->next; else head = cur->next;
            if (cur->next) cur->next->prev = cur->prev; else tail = cur->prev;
            delete cur;
            --size;
            return true;
        }
    }
    return false;
}

Song* Queue::dequeue() {
    if (!head) return nullptr;

    Song* front = head;
    head = head->next;
    if (head) head->prev = nullptr; else tail = nullptr;

    front->next = nullptr;
    front->prev = nullptr;
    --size;
    return front;
}

void Queue::shuffle() {
    if (size < 2) return;

    // Collect the existing nodes into an array...
    std::vector<Song*> nodes;
    nodes.reserve(size);
    for (Song* cur = head; cur; cur = cur->next) nodes.push_back(cur);

    // ...Fisher-Yates shuffle the array...
    static std::mt19937 rng{std::random_device{}()};
    for (int i = static_cast<int>(nodes.size()) - 1; i > 0; --i) {
        std::uniform_int_distribution<int> pick(0, i);
        std::swap(nodes[i], nodes[pick(rng)]);
    }

    // ...then relink the same nodes in the new order.
    head = nodes.front();
    tail = nodes.back();
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        nodes[i]->prev = (i == 0) ? nullptr : nodes[i - 1];
        nodes[i]->next = (i + 1 == nodes.size()) ? nullptr : nodes[i + 1];
    }
}

int Queue::get_size() const { return size; }
bool Queue::is_empty() const { return size == 0; }

void Queue::display() const {
    if (!head) {
        std::cout << "  (queue is empty)\n";
        return;
    }
    int i = 1;
    for (Song* cur = head; cur; cur = cur->next, ++i) {
        std::cout << "  " << i << ". " << cur->song_title << " ("
                  << std::fixed << std::setprecision(2) << cur->song_length
                  << " min)\n";
    }
}
