#include <iostream>
#include <list>
#include <string>

void printTracks(const std::list<std::string>& tracks) {
    for (auto it = tracks.begin(); it != tracks.end(); ++it) {
        if (it != tracks.begin()) std::cout << ' ';
        std::cout << *it;
    }
    std::cout << '\n';
}

int main() {
    std::list<std::string> tracks{
        "Pulse", "LongRoadMix", "SunriseRemix", "Echo", "Night"
    };

    auto it = tracks.begin();
    ++it;
    tracks.insert(it, "Flash");
    printTracks(tracks);

    it = tracks.begin();
    while (it != tracks.end()) {
        if (it->size() > 10) {
            it = tracks.erase(it);
        } else {
            ++it;
        }
    }
    printTracks(tracks);

    std::string last = tracks.back();
    tracks.pop_back();
    tracks.push_front(last);
    printTracks(tracks);
}
