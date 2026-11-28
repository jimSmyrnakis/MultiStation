#pragma once

#include <algorithm>
#include <functional>
#include <memory>
#include <unordered_set>
#include <utility>
#include <vector>

namespace MultiStation {

    /// Directed acyclic graph owning copies of its values.
    /// Values identify nodes using Equal; equivalent values cannot be added twice.
    template<typename T, typename Equal = std::equal_to<T>>
    class DAG {
    private:
        struct Node {
            explicit Node(const T& value) : data(value) {}
            T data;
            std::vector<Node*> children;
        };

    public:
        DAG() = default;
        DAG(const DAG&) = delete;
        DAG& operator=(const DAG&) = delete;
        DAG(DAG&&) = default;
        DAG& operator=(DAG&&) = default;

        /// Copies a value into the graph; returns false if it already exists.
        bool Add(const T& data) {
            if (FindNode(data)) return false;
            m_nodes.push_back(std::make_unique<Node>(data));
            return true;
        }

        /// Removes a node and its edges, leaving other nodes intact.
        bool Remove(const T& data) {
            Node* node = FindNode(data);
            if (!node) return false;
            for (const auto& entry : m_nodes) {
                auto& children = entry->children;
                children.erase(std::remove(children.begin(), children.end(), node), children.end());
            }
            auto it = std::find_if(m_nodes.begin(), m_nodes.end(),
                [node](const auto& entry) { return entry.get() == node; });
            m_nodes.erase(it);
            return true;
        }

        bool HasNode(const T& data) const { return FindNode(data) != nullptr; }
        void Clear() noexcept { m_nodes.clear(); }
        bool IsEmpty() const noexcept { return m_nodes.empty(); }

        bool AddEdge(const T& parent, const T& child) {
            bool hasCycle = false;
            return AddEdge(parent, child, hasCycle);
        }

        /// hasCycle is true only when the proposed edge creates a cycle.
        bool AddEdge(const T& parent, const T& child, bool& hasCycle) {
            hasCycle = false;
            Node* parentNode = FindNode(parent);
            Node* childNode = FindNode(child);
            if (!parentNode || !childNode) return false;
            if (std::find(parentNode->children.begin(), parentNode->children.end(), childNode)
                != parentNode->children.end()) return false;
            if (CanReach(childNode, parentNode)) {
                hasCycle = true;
                return false;
            }
            parentNode->children.push_back(childNode);
            return true;
        }

        bool RemoveEdge(const T& parent, const T& child) {
            Node* parentNode = FindNode(parent);
            Node* childNode = FindNode(child);
            if (!parentNode || !childNode) return false;
            auto& children = parentNode->children;
            auto it = std::find(children.begin(), children.end(), childNode);
            if (it == children.end()) return false;
            children.erase(it);
            return true;
        }

        /// Returns copies of the children; an unknown value returns an empty vector.
        std::vector<T> GetChildrenOf(const T& data) const {
            std::vector<T> result;
            const Node* node = FindNode(data);
            if (!node) return result;
            result.reserve(node->children.size());
            for (const Node* child : node->children) result.push_back(child->data);
            return result;
        }

        /// Returns copies of the parents; an unknown value returns an empty vector.
        std::vector<T> GetParentsOf(const T& data) const {
            std::vector<T> result;
            const Node* node = FindNode(data);
            if (!node) return result;
            for (const auto& entry : m_nodes) {
                if (std::find(entry->children.begin(), entry->children.end(), node) != entry->children.end())
                    result.push_back(entry->data);
            }
            return result;
        }

        /// Returns independent value snapshots, grouped from leaves upward.
        std::vector<std::vector<T>> GetLeafLevels() const {
            std::unordered_set<const Node*> remaining;
            for (const auto& node : m_nodes) remaining.insert(node.get());
            std::vector<std::vector<T>> levels;
            while (!remaining.empty()) {
                std::vector<const Node*> leaves;
                for (const auto& node : m_nodes) {
                    if (!remaining.contains(node.get())) continue;
                    const bool hasRemainingChild = std::any_of(node->children.begin(), node->children.end(),
                        [&remaining](const Node* child) { return remaining.contains(child); });
                    if (!hasRemainingChild) leaves.push_back(node.get());
                }
                auto& level = levels.emplace_back();
                for (const Node* leaf : leaves) {
                    level.push_back(leaf->data);
                    remaining.erase(leaf);
                }
            }
            return levels;
        }

    private:
        Node* FindNode(const T& data) const {
            for (const auto& node : m_nodes) {
                if (m_equal(node->data, data)) return node.get();
            }
            return nullptr;
        }

        bool CanReach(const Node* start, const Node* target) const {
            std::vector<const Node*> pending{start};
            std::unordered_set<const Node*> visited;
            while (!pending.empty()) {
                const Node* node = pending.back();
                pending.pop_back();
                if (node == target) return true;
                if (!visited.insert(node).second) continue;
                for (const Node* child : node->children) pending.push_back(child);
            }
            return false;
        }

        Equal m_equal{};
        std::vector<std::unique_ptr<Node>> m_nodes;
    };
}
