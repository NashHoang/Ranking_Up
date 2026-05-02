#include "PlayerStream.hpp"

class VectorPlayerStreamImpl {};

VectorPlayerStream::VectorPlayerStream(const std::vector<Player>& players)
    : players_(players), index_(0) {}

Player VectorPlayerStream::nextPlayer() {
    if (index_ >= players_.size()) {
        throw std::runtime_error("No more players");
    }
    return players_[index_++];
}

size_t VectorPlayerStream::remaining() const {
    return players_.size() - index_;
}