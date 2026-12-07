// CSE 101 Programming Assignment: Six Degrees of Kevin Bacon
// Name:
// CruzID:
//
// Implement every function declared in graph.h. You may add your own helper
// functions, but mark them static. Do not use std::queue, std::deque, or
// std::priority_queue: use your own Queue from queue.h.
#include "graph.h"
#include "queue.h"

// ---------------------------------------------------------------------------
// Part 2: building the graph (Section 4)
// ---------------------------------------------------------------------------

int addActor(Graph& g, const std::string& name) {
    int existing = findActor(g, name);
    if (existing != -1) return existing;

    int id = g.actorName.size();
    g.actorName.push_back(name);
    g.actorId[name] = id;
    g.adj.push_back(std::vector<Edge>());
    return id;
}

int findActor(const Graph& g, const std::string& name) {
    auto it = g.actorId.find(name);
    if (it == g.actorId.end()) return -1;
    return it->second;
}

void addMovie(Graph& g, const std::string& title, const std::vector<int>& cast) {
    int movie = g.movieTitle.size();
    g.movieTitle.push_back(title);

    for (int i = 0; i < (int)cast.size(); i++) {
        for (int j = i + 1; j < (int)cast.size(); j++) {
            if (cast[i] != cast[j]) {
                int a = cast[i];
                int b = cast[j];
                g.adj[a].push_back(Edge{b, movie});
                g.adj[b].push_back(Edge{a, movie});
            }
        }
    }
}

int costars(const Graph& g, int actor) {
    std::vector<bool> seen(g.adj.size(), false);
    int total = 0;
    for (int i = 0; i < (int)g.adj[actor].size(); i++) {
        int other = g.adj[actor][i].actor;
        if (!seen[other]) {
            seen[other] = true;
            total++;
        }
    }
    return total;
}

int common(const Graph& g, int a, int b) {
    std::vector<bool> workedWithA(g.adj.size(), false);
    for (int i = 0; i < (int)g.adj[a].size(); i++) {
        workedWithA[g.adj[a][i].actor] = true;
    }

    int total = 0;
    for (int i = 0; i < (int)g.adj[b].size(); i++) {
        int x = g.adj[b][i].actor;
        if (x != a && x != b && workedWithA[x]) {
            total++;
            workedWithA[x] = false;
        }
    }
    return total;
}

// ---------------------------------------------------------------------------
// Part 3: shortest paths (Section 5)
// ---------------------------------------------------------------------------

void bfs(const Graph& g, int source, int blocked, int maxDist,
         std::vector<int>& dist, std::vector<Edge>& parent) {
    int n = static_cast<int>(g.adj.size());
    dist.assign(n, -1);
    parent.assign(n, Edge{-1, -1});

    Queue q;
    dist[source] = 0;
    enqueue(q, source);

    while (!isEmpty(q)) {
        int u = dequeue(q);

        // actors at maxDist are discovered but not expanded
        if (maxDist != -1 && dist[u] >= maxDist) continue;

        for (const Edge& e : g.adj[u]) {
            int v = e.actor;
            if (v == blocked || dist[v] != -1) continue;
            dist[v] = dist[u] + 1;
            parent[v] = Edge{u, e.movie};
            enqueue(q, v);
        }
    }
}
std::string formatPath(const Graph& g, int source, int target,
                       const std::vector<Edge>& parent) {
    std::string name = g.actorName[target];
    if (target == source) return name;

    const Edge& p = parent[target];
    return formatPath(g, source, p.actor, parent)
         + " -(" + g.movieTitle[p.movie] + ")- " + name;
}

// ---------------------------------------------------------------------------
// Part 4: one BFS, different questions (Section 6)
// ---------------------------------------------------------------------------

int within(const Graph& g, int actor, int k) {
    if (k < 1) return 0;

    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, actor, -1, k, dist, parent);

    int count = 0;
    for (int d : dist) {
        if (d >= 1) count++;
    }
    return count;
}

int farthest(const Graph& g, int actor) {
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, actor, -1, -1, dist, parent);

    int best = 0;
    for (int d : dist) {
        if (d > best) best = d;
    }
    return best;
}

int avoid(const Graph& g, int a, int b, int blocked) {
    if (blocked == a || blocked == b) return -1;

    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, a, blocked, -1, dist, parent);

    return dist[b];
}

// ---------------------------------------------------------------------------
// Part 5: new BFS techniques (Section 7)
// ---------------------------------------------------------------------------

int countShortestPaths(const Graph& g, int a, int b) {
    if (a == b) return 1;
    const int MOD = 1000000007;
    int n = g.adj.size();
    std::vector<int> dist(n, -1);
    std::vector<int> ways(n, 0);
    std::vector<int> lastFrom(n, -1);
    Queue q;
    dist[a] = 0;
    ways[a] = 1;
    enqueue(q, a);
    while (!isEmpty(q)) {
        int u = dequeue(q);
        for (int i = 0; i < (int)g.adj[u].size(); i++) {
            int v = g.adj[u][i].actor;
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                enqueue(q, v);
            }
            if (dist[v] == dist[u] + 1 && lastFrom[v] != u) {
                lastFrom[v] = u;
                ways[v] = (ways[v] + ways[u]) % MOD;
            }
        }
    }
    return ways[b];
}

int meet(const Graph& g, int a, int b) {
    if (a == b) return 1;
    std::vector<int> distA, distB;
    std::vector<Edge> parentA, parentB;
    bfs(g, a, -1, -1, distA, parentA);
    bfs(g, b, -1, -1, distB, parentB);
    if (distA[b] == -1) return 0;
    int total = 0;
    for (int i = 0; i < (int)distA.size(); i++) {
        if (distA[i] != -1 && distB[i] != -1 && distA[i] + distB[i] == distA[b]) {
            total++;
        }
    }
    return total;
}
