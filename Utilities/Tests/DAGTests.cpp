#include "../Source/DAG/DAG.hpp"
#include <algorithm>
#include <cassert>
#include <string>
#include <utility>

using MultiStation::DAG;

struct Value {
    int id;
    std::string text;
    bool operator==(const Value& other) const { return id == other.id; }
};

static bool Contains(const std::vector<Value>& values, int id) {
    return std::any_of(values.begin(), values.end(),
        [id](const Value& value) { return value.id == id; });
}

int main() {
    DAG<Value> graph;
    Value root{1, "root"};
    Value left{2, "left"};
    Value right{3, "right"};
    Value leaf{4, "leaf"};
    assert(graph.IsEmpty());
    assert(graph.Add(root) && graph.Add(left) && graph.Add(right) && graph.Add(leaf));
    assert(!graph.Add(Value{1, "duplicate"}));
    root.text = "changed";
    assert(graph.HasNode(root));
    assert(graph.AddEdge(root, left));
    assert(graph.AddEdge(root, right));
    assert(graph.AddEdge(left, leaf));
    assert(graph.AddEdge(right, leaf));

    bool cycle = true;
    assert(!graph.AddEdge(root, left, cycle) && !cycle);
    assert(!graph.AddEdge(leaf, root, cycle) && cycle);
    assert(!graph.AddEdge(root, root, cycle) && cycle);
    assert(!graph.AddEdge(root, Value{9, ""}, cycle) && !cycle);
    auto parents = graph.GetParentsOf(leaf);
    assert(parents.size() == 2 && Contains(parents, 2) && Contains(parents, 3));
    auto levels = graph.GetLeafLevels();
    assert(levels.size() == 3 && levels[0].size() == 1 && Contains(levels[0], 4));
    assert(levels[1].size() == 2 && Contains(levels[1], 2) && Contains(levels[1], 3));
    assert(levels[2].size() == 1 && levels[2][0].text == "root");

    assert(graph.RemoveEdge(right, leaf));
    assert(!graph.RemoveEdge(right, leaf));
    assert(graph.Remove(left));
    assert(!graph.HasNode(left));
    assert(graph.GetParentsOf(leaf).empty());
    assert(graph.GetChildrenOf(root).size() == 1);
    assert(levels[1].size() == 2); // Returned copies survive mutations.

    DAG<Value> moved = std::move(graph);
    assert(moved.HasNode(root) && moved.HasNode(leaf));
    assert(moved.AddEdge(right, leaf));
    moved.Clear();
    assert(moved.IsEmpty() && moved.GetLeafLevels().empty());
}
