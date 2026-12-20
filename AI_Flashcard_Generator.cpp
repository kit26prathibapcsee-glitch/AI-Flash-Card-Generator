// AI Flashcard Generator - Mini Project (C++17)
// Features: NLP keyword scoring (TF), automatic Definition + Cloze card generation,
// difficulty grading, SM-2 spaced repetition, quiz scoring, save/load deck, CSV export.
// Compile: g++ -std=c++17 AI_Flashcard_Generator.cpp -o flashcard
#include <bits/stdc++.h>
using namespace std;

struct Card {
    string q, a;
    int difficulty = 1;      // 1 Easy, 2 Medium, 3 Hard
    double ef = 2.5;         // SM-2 easiness factor
    int interval = 0, reps = 0, due = 0;
};

vector<Card> deck;
int dayCounter = 0;          // simulated study day

const set<string> STOP = {"the","a","an","is","are","was","were","of","to","in","on","and","or","for","with",
    "as","by","at","from","that","this","it","its","be","been","can","which","also","into","their","these",
    "those","has","have","had","will","such","than","then","but","not","more","most","other","some","used"};

string lower(string s) { for (auto &c : s) c = tolower((unsigned char)c); return s; }
string clean(string w) {
    string r; for (char c : w) if (isalnum((unsigned char)c)) r += c; return lower(r);
}
string trim(const string &s) {
    size_t b = s.find_first_not_of(" \t\r\n"), e = s.find_last_not_of(" \t\r\n");
    return b == string::npos ? "" : s.substr(b, e - b + 1);
}

vector<string> splitSentences(const string &text) {
    vector<string> out; string cur;
    for (char c : text) {
        if (c == '.' || c == '!' || c == '?') { if (!trim(cur).empty()) out.push_back(trim(cur)); cur.clear(); }
        else cur += (c == '\n' ? ' ' : c);
    }
    if (!trim(cur).empty()) out.push_back(trim(cur));
    return out;
}
vector<string> words(const string &s) {
    vector<string> w; stringstream ss(s); string t;
    while (ss >> t) w.push_back(t);
    return w;
}

// ---------- AI core: generate flashcards from raw text ----------
void generate(const string &text, int maxCards) {
    auto sents = splitSentences(text);
    map<string,int> tf;
    for (auto &s : sents) for (auto &w : words(s)) { string c = clean(w); if (c.size() > 3 && !STOP.count(c)) tf[c]++; }

    struct Scored { string s; double score; };
    vector<Scored> sc;
    for (auto &s : sents) {
        auto ws = words(s); if (ws.size() < 6) continue;
        double sum = 0; for (auto &w : ws) { string c = clean(w); if (tf.count(c)) sum += tf[c]; }
        sc.push_back({s, sum / sqrt((double)ws.size())});
    }
    sort(sc.begin(), sc.end(), [](const Scored &x, const Scored &y) { return x.score > y.score; });

    int made = 0;
    const vector<string> defs = {" is ", " are ", " refers to ", " means "};
    for (auto &item : sc) {
        if (made >= maxCards) break;
        Card c; string s = item.s; string ls = lower(s); bool done = false;
        for (auto &d : defs) {                       // Definition card
            size_t p = ls.find(d);
            if (p != string::npos && p > 0 && words(s.substr(0, p)).size() <= 5) {
                c.q = "What " + trim(d) + " " + s.substr(0, p) + "?";
                c.a = trim(s.substr(p + d.size())); done = true; break;
            }
        }
        string key = "";
        if (!done) {                                  // Cloze card: hide best keyword
            int best = 0;
            for (auto &w : words(s)) { string cw = clean(w); if (tf.count(cw) && tf[cw] >= best && cw.size() > 3) { best = tf[cw]; key = w; } }
            if (key.empty()) continue;
            string kc = clean(key); string q;
            for (auto &w : words(s)) q += (clean(w) == kc ? string("_____") : w) + " ";
            c.q = "Fill in the blank: " + trim(q); c.a = kc;
        }
        int len = words(s).size();                    // Difficulty grading
        c.difficulty = len < 10 ? 1 : (len < 18 ? 2 : 3);
        c.due = dayCounter;
        deck.push_back(c); made++;
    }
    cout << "\n[AI] " << made << " flashcards generated from " << sents.size() << " sentences.\n";
}

// ---------- SM-2 spaced repetition ----------
void sm2(Card &c, int quality) {
    if (quality < 3) { c.reps = 0; c.interval = 1; }
    else {
        c.reps++;
        c.interval = c.reps == 1 ? 1 : (c.reps == 2 ? 6 : (int)round(c.interval * c.ef));
    }
    c.ef = max(1.3, c.ef + 0.1 - (5 - quality) * (0.08 + (5 - quality) * 0.02));
    c.due = dayCounter + c.interval;
}

void review() {
    int done = 0, total = 0;
    for (auto &c : deck) {
        if (c.due > dayCounter) continue;
        total++;
        cout << "\n[" << (c.difficulty == 1 ? "Easy" : c.difficulty == 2 ? "Medium" : "Hard") << "] Q: " << c.q
             << "\n(press Enter to see answer)"; string tmp; getline(cin, tmp);
        cout << "A: " << c.a << "\nRate recall 0(forgot) - 5(perfect): ";
        int r; if (!(cin >> r)) return; cin.ignore(10000, '\n');
        r = max(0, min(5, r)); sm2(c, r); if (r >= 3) done++;
        cout << "Next review in " << c.interval << " day(s).\n";
    }
    if (!total) cout << "\nNo cards due today. Use option 5 to advance a day.\n";
    else cout << "\nSession score: " << done << "/" << total << " (" << 100 * done / total << "%)\n";
}

void show() {
    if (deck.empty()) { cout << "\nDeck is empty.\n"; return; }
    int i = 1; for (auto &c : deck) cout << "\n#" << i++ << " Q: " << c.q << "\n   A: " << c.a << "  (due day " << c.due << ")";
    cout << "\n";
}
void save(const string &f) {
    ofstream o(f); for (auto &c : deck) o << c.q << '\t' << c.a << '\t' << c.difficulty << '\t' << c.ef << '\t' << c.interval << '\t' << c.reps << '\t' << c.due << '\n';
    cout << "Saved " << deck.size() << " cards to " << f << "\n";
}
void load(const string &f) {
    ifstream in(f); if (!in) { cout << "File not found.\n"; return; }
    deck.clear(); string line;
    while (getline(in, line)) {
        stringstream ss(line); Card c; string t;
        getline(ss, c.q, '\t'); getline(ss, c.a, '\t');
        getline(ss, t, '\t'); c.difficulty = stoi(t); getline(ss, t, '\t'); c.ef = stod(t);
        getline(ss, t, '\t'); c.interval = stoi(t); getline(ss, t, '\t'); c.reps = stoi(t);
        getline(ss, t, '\t'); c.due = stoi(t); deck.push_back(c);
    }
    cout << "Loaded " << deck.size() << " cards.\n";
}
void exportCSV(const string &f) {
    ofstream o(f); o << "Question,Answer,Difficulty\n";
    for (auto &c : deck) o << '"' << c.q << "\",\"" << c.a << "\"," << c.difficulty << '\n';
    cout << "Exported to " << f << " (import into Anki/Quizlet)\n";
}

int main() {
    cout << "=====================================\n   AI FLASHCARD GENERATOR (C++)\n=====================================\n";
    int ch;
    do {
        cout << "\n1. Generate flashcards from pasted text\n2. Generate from text file\n3. View deck\n4. Study (spaced repetition)\n"
                "5. Next day\n6. Save deck\n7. Load deck\n8. Export CSV\n0. Exit\nChoice: ";
        if (!(cin >> ch)) break; cin.ignore(10000, '\n');
        if (ch == 1) {
            cout << "Paste notes (finish with a line containing only END):\n"; string line, text;
            while (getline(cin, line) && trim(line) != "END") text += line + " ";
            generate(text, 10);
        } else if (ch == 2) {
            cout << "File name: "; string f; getline(cin, f); ifstream in(f);
            if (!in) { cout << "Cannot open file.\n"; continue; }
            stringstream b; b << in.rdbuf(); generate(b.str(), 15);
        } else if (ch == 3) show();
        else if (ch == 4) review();
        else if (ch == 5) { dayCounter++; cout << "Now study day " << dayCounter << "\n"; }
        else if (ch == 6) save("deck.txt");
        else if (ch == 7) load("deck.txt");
        else if (ch == 8) exportCSV("deck.csv");
    } while (ch != 0);
    cout << "Goodbye! Keep studying.\n";
    return 0;
}
