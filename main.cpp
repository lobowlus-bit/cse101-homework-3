// CSE 101 Programming Assignment: Six Degrees of Kevin Bacon
// Name:
// CruzID:
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "graph.h"

// ===========================================================================
// PROVIDED: answering one query. Do not change this function.
// words holds the words of one line of the input file, in order.
// ===========================================================================
static std::string number(int x) { return std::to_string(x); }

static std::string answerQuery(const Graph& g, const std::vector<std::string>& words) {
    const std::string& kind = words[0];

    if (kind == "COSTARS" || kind == "FARTHEST" || kind == "WITHIN") {
        int a = findActor(g, words[1]);
        if (a == -1) return "-1";
        if (kind == "COSTARS") return number(costars(g, a));
        if (kind == "FARTHEST") return number(farthest(g, a));
        return number(within(g, a, std::stoi(words[2])));
    }

    if (kind == "COMMON" || kind == "COUNT" || kind == "MEET" || kind == "AVOID") {
        int a = findActor(g, words[1]);
        int b = findActor(g, words[2]);
        if (a == -1 || b == -1) return "-1";
        if (kind == "COMMON") return number(common(g, a, b));
        if (kind == "COUNT") return number(countShortestPaths(g, a, b));
        if (kind == "MEET") return number(meet(g, a, b));
        return number(avoid(g, a, b, findActor(g, words[3])));  // C not present: nothing blocked
    }

    // No keyword: the line is ACTOR1 ACTOR2, and the answer is a shortest path
    int a = findActor(g, words[0]);
    int b = findActor(g, words[1]);
    if (a == -1 || b == -1) return "Not present";
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, a, -1, -1, dist, parent);
    if (dist[b] == -1) return "Not present";
    return formatPath(g, a, b, parent);
}

// ===========================================================================
// YOUR CODE: reading the data file, reading the input file, writing output
// ===========================================================================

// Reads the data file at path into g and returns true, or returns false if the
// file cannot be opened. Each line is a movie title followed by the names of
// its actors, separated by spaces (Section 8.1).
static bool loadData(Graph& g, const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) return false;

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream in(line);
        std::string title;
        if (!(in >> title)) continue;

        std::vector<int> cast;
        std::string name;
        while (in >> name) {
            cast.push_back(addActor(g, name));
        }
        addMovie(g, title, cast);
    }
    return true;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: ./sixdegrees <input_file> <output_file>" << std::endl;
        return 1;
    }

    Graph g;
    if (!loadData(g, "cleaned_movielist.txt")) {
        std::cerr << "Error: cannot open cleaned_movielist.txt" << std::endl;
        return 1;
    }

    std::ifstream inFile(argv[1]);
    if (!inFile.is_open()) {
        std::cerr << "Error: cannot open " << argv[1] << std::endl;
        return 1;
    }
    std::ofstream outFile(argv[2]);
    if (!outFile.is_open()) {
        std::cerr << "Error: cannot open " << argv[2] << std::endl;
        return 1;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        std::istringstream in(line);
        std::vector<std::string> words;
        std::string word;
        while (in >> word) {
            words.push_back(word);
        }
        if (!words.empty()) outFile << answerQuery(g, words) << "\n";
    }

    return 0;
}
