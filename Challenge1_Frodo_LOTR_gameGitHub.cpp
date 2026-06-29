#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Pos { // Yep, this is the position struct. No, it doesn't need more drama. (But I love drama.)
    int r; // row index
    int c; // column index
};

bool samepos(const Pos &a, const Pos &b) { // Two things in the same place = bad, let's stop that.*rolls eyes* 
    return a.r == b.r && a.c == b.c;
}

bool adjacent(const Pos &a, const Pos &b) { // Are they cheek-to-cheek? If yes, game over.
    return max(abs(a.r - b.r), abs(a.c - b.c)) == 1;
}

Pos randompos() { // Random position generator that also pretends to be fair.
    return {rand() % 10, rand() % 10};
}

Pos randomemptypos(const vector<Pos> &blocked) { // Give me an empty square, like I have time to babysit.
    while (true) {
        Pos p = randompos(); // Random guess at a free spot.
        bool ok = true; // Assume it's free until proven otherwise.
        for (auto &q : blocked) {
            if (samepos(p, q)) {
                ok = false; // Already taken. Shocking. (Not really shocking)
                break;
            }
        }
        if (ok) {
            return p;
        }
    }
}

Pos movedelta(char cmd) { // the frick is delta? Oh the fancy way of saying "change" in "position" (I should've have used the word compass instead of delta)
    Pos d = {0, 0};
    switch (cmd) { // Switch case thingie to determine the direction pf movement based on the input
        case '1': d.r = 1; d.c = -1; break;
        case '2': d.r = 1; break;
        case '3': d.r = 1; d.c = 1; break;
        case '4': d.c = -1; break;
        case '6': d.c = 1; break;
        case '7': d.r = -1; d.c = -1; break;
        case '8': d.r = -1; break;
        case '9': d.r = -1; d.c = 1; break; // 1 to 9 is the numpad 
        case 'N': case 'n': d.r = -1; break;
        case 'S': case 's': d.r = 1; break;
        case 'W': case 'w': d.c = -1; break;
        case 'E': case 'e': d.c = 1; break; // N, S, E, W is the compass Directions
        default: break; // If the input isn't valid, then there is no movement 
    } // Nobody Eats Soggy Waffles (Wait, how is this related to the code?)
    return d;
}

bool inbound(const Pos &p) { // yep, this just checks if Frodo is still inside the forest. (I hope he dies)
    return p.r >= 0 && p.r < 10 && p.c >= 0 && p.c < 10; // 10x10 grid 
}

Pos randomridermove(const Pos &r) { // random rider shuffle, because they clearly don't care.
    static const Pos moves[9] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 0}, {0, 1}, {1, -1}, {1, 0}, {1, 1}}; // 9 possible moves 
    Pos next;
    do {
        const Pos &delta = moves[rand() % 9]; // Randomly picks one of the 9 possible moves 
        next.r = r.r + delta.r;
        next.c = r.c + delta.c;
    } while (!inbound(next));
    return next;
}

void printforest(const Pos &frodo, const vector<Pos> &riders, const Pos &exitpos, bool ringavailable) {
    char grid[10][10]; // the griddddddddddddddddddddddddddddddddddddddddddddddddddddd
    for (int r = 0; r < 10; r++) {
        for (int c = 0; c < 10; c++) {
            grid[r][c] = '.'; // Empty space is represented by a dot
        }
    }
    grid[exitpos.r][exitpos.c] = 'E'; // The exit is E
    for (auto &r : riders) {
        if (!samepos(r, exitpos)) {
            grid[r.r][r.c] = 'R';
        }
    }
    grid[frodo.r][frodo.c] = 'F'; // Frodo is F (I hope he dies)
    cout << "\nForest map:\n";
    for (int r = 0; r < 10; r++) {
        for (int c = 0; c < 10; c++) {
            cout << grid[r][c] << ' ';
        }
        cout << '\n';
    }
    cout << "Ring available: " << (ringavailable ? "YES" : "NO") << "\n"; // RINGGGGGGGGGGGGG
}

int main() {
    srand((unsigned)time(NULL));
    cout << "Frodo is trapped in the Dark Forest. Reach the Exit (E) and avoid the Dark Riders (R)." << endl;
    cout << "Move with 1-9 on the numpad (no 5) or N S E W. Type R to use the ring once per level." << endl;

    for (int level = 1; level <= 10; level++) {
        int ridercount = level * 3;
        vector<Pos> blocked;
        Pos frodo = randomemptypos(blocked); // Frodo starts somewhere random because fate hates him.
        blocked.push_back(frodo);
        Pos exitpos = randomemptypos(blocked); // Exit can't be on Frodo, obviously.
        blocked.push_back(exitpos);

        vector<Pos> riders;
        while ((int)riders.size() < ridercount) {
            Pos riderpos = randomemptypos(blocked); // Let's not spawn in the same place or we can't play 
            riders.push_back(riderpos); // Add the new rider to the list of riders 
            blocked.push_back(riderpos);
        }

        bool ringavailable = true; // Ring could be used once per level 
        // The ring is used to make Frodo invisible and freeze the Riders for 3 moves (i really do hope he dies)
        bool levelcomplete = false;
        bool frododead = false; // If Frodo dies, the game ends. (I hope he dies)

        while (true) {
            cout << "\n=== Level " << level << " ===" << endl;
            printforest(frodo, riders, exitpos, ringavailable); // Displaying the current status of the dark mysterous forest
            if (samepos(frodo, exitpos)) {
                levelcomplete = true; // If he's on the exit, he completes the level (I hope he doesn't make it) 
                break;
            }
            if (frododead) { // If he's dead, in which I want him to be 
                break; // Yay! Frodo dies! 
            }

            cout << "Enter move (1,2,3,4,6,7,8,9 or N,S,E,W) or R for ring: "; // Prompts the user
            char cmd;
            cin >> cmd;
            bool usedring = false; // flag to check if the ring has been used

            if (cmd == 'R' || cmd == 'r') { // If user wants ring, we check if avaliable
                if (!ringavailable) {
                    cout << "Ring already spent. No second chances here." << endl;
                    continue;
                }
                usedring = true; // User had used the ring now flag is set to true
                ringavailable = false; //Ring will no longer be avaliable
                cout << "Ring activated. Frodo is invisible and the Riders freeze for 3 moves." << endl; // Yay or Nay....ummm we can move 3 moves now!

                for (int movecount = 1; movecount <= 3; movecount++) { // Loop for 3 moves
                    cout << "Ring move " << movecount << " of 3. Enter direction: ";
                    cin >> cmd;
                    Pos delta = movedelta(cmd); // Get the change in pos based on user input
                    if (delta.r == 0 && delta.c == 0) { // Invalid move
                        cout << "Invalid move. Frodo stays put. Don't waste it." << endl; 
                        continue;
                    }
                    Pos next = {frodo.r + delta.r, frodo.c + delta.c}; // Calc the position after move
                    if (!inbound(next)) {
                        cout << "Out of bounds. Frodo freezes in place like a fool." << endl;
                        continue;
                    }
                    frodo = next; // Update Frodo's position
                    cout << "Frodo moves to (" << frodo.r << ", " << frodo.c << ")." << endl; // Display new position
                    if (samepos(frodo, exitpos)) {
                        levelcomplete = true; // If Frido reach exit, he completes the level
                        break;
                    }
                }
                if (levelcomplete) {
                    break; // Break out of loop once level is complete
                }
                cout << "Ring time is over. Back to worrying about Riders." << endl;
            }

            if (!usedring) {
                Pos delta = movedelta(cmd);
                if (delta.r == 0 && delta.c == 0) { // Invalud command
                    cout << "Invalid command. Use 1,2,3,4,6,7,8,9 or N,S,E,W, please." << endl;
                    continue;
                }
                Pos next = {frodo.r + delta.r, frodo.c + delta.c};
                if (!inbound(next)) { // If Frodo tries to leave the forect, he can't-
                    cout << "Can't leave the forest. Frodo is not that dumb, but close." << endl;
                    continue;
                }
                frodo = next;
            }

            if (samepos(frodo, exitpos)) {
                levelcomplete = true;
                break;
            }

            vector<Pos> newriders; // New positions for the riders after they move
            for (auto &riderpos : riders) {
                if (adjacent(riderpos, frodo) || samepos(riderpos, frodo)) {
                    newriders.push_back(frodo); // Rider captures Frodo GAME OVER RIP
                    frododead = true; // Frodo = dead, game over
                    break;
                }
                Pos nextrider = randomridermove(riderpos); // Rider moves randomly
                if (samepos(nextrider, frodo)) {
                    newriders.push_back(nextrider); // Rider captures Frodo, game over
                    frododead = true;
                    break;
                }
                newriders.push_back(nextrider); // Update rider's position 
            }
            riders.swap(newriders); // Update riders' position with the new postions 

            if (frododead) {
                break;
            }
            for (auto &riderpos : riders) { // Check if any rider is on Frodo's position after moving
                if (samepos(riderpos, frodo)) {
                    frododead = true; // Frodo = dead, game over
                    break;
                }
            }
            if (frododead) {
                break; 
            }
        }

        if (frododead) {
            cout << "Frodo was captured on level " << level << ". No surprise." << endl; // Yayyyyyyyy! Frodo dies! 
            break;
        }
        if (levelcomplete) {
            cout << "Frodo reached the Exit on level " << level << ". You can almost hear the dramatic music." << endl; // Wish there was music 
            if (level == 10) {
                cout << "After 10 levels, Frodo escaped the Dark Forest. Good job surviving, I guess." << endl;
                break;
            }
            cout << "Getting ready for level " << level + 1 << " with even more Dark Riders. Happy now?" << endl;
            continue;
        }
    }

    return 0;

    ///Ughhhhhhhhhhhhhhhhh
}
