#pragma once

#include <algorithm>
#include <memory>
#include <utility>
#include <vector>

namespace MultiStation {

    // Nodes are owned by the tree; data may also be shared with callers.
    // Data object addresses identify nodes and must be unique within a tree.
    template<typename T>
    class Tree {
    private:
        struct Node {
            explicit Node(std::shared_ptr<T> value);

            std::shared_ptr<T> data;
            Node* parent = nullptr;
            std::vector<Node*> children;
        };

    public:
        Tree() = default;
        Tree(const Tree&) = delete;
        Tree& operator=(const Tree&) = delete;
        Tree(Tree&&) = default;
        Tree& operator=(Tree&&) = default;

        // New nodes start without a parent. Null and duplicate data are rejected.
        bool Add(const std::shared_ptr<T>& data);

        // Removing a node makes its children top-level nodes.
        bool Remove(const std::shared_ptr<T>& data) noexcept;

        bool HasNode(const std::shared_ptr<T>& data) const noexcept;
        void Clear() noexcept;
        bool IsEmpty() const noexcept;

        // Both nodes must exist. A null parent detaches the node.
        // Rejecting ancestors as parents prevents cycles.
        bool SetParent(const std::shared_ptr<T>& data, const std::shared_ptr<T>& parentData);

        // Returns a snapshot; an unknown node has no children in the result.
        std::vector<std::shared_ptr<T>> GetChildrenOf(const std::shared_ptr<T>& data) const;

    private:
        Node* FindNode(const T* data) const noexcept;

        std::vector<std::unique_ptr<Node>> m_nodes;
    };

    template<typename T>
    Tree<T>::Node::Node(std::shared_ptr<T> value) : data(std::move(value)) {}

    template<typename T>
    bool Tree<T>::Add(const std::shared_ptr<T>& data) {
            if (!data || FindNode(data.get())) return false;
            m_nodes.push_back(std::make_unique<Node>(data));
            return true;
        }

    template<typename T>
    bool Tree<T>::Remove(const std::shared_ptr<T>& data) noexcept {
            Node* node = FindNode(data.get());
            if (!node) return false;

            if (node->parent) {
                auto& siblings = node->parent->children;
                siblings.erase(std::remove(siblings.begin(), siblings.end(), node), siblings.end());
            }
            for (Node* child : node->children) child->parent = nullptr;

            auto it = std::find_if(m_nodes.begin(), m_nodes.end(),
                [node](const auto& entry) { return entry.get() == node; });
            m_nodes.erase(it);
            return true;
        }

    template<typename T>
    bool Tree<T>::HasNode(const std::shared_ptr<T>& data) const noexcept {
            return FindNode(data.get()) != nullptr;
        }

    template<typename T>
    void Tree<T>::Clear() noexcept { m_nodes.clear(); }

    template<typename T>
    bool Tree<T>::IsEmpty() const noexcept { return m_nodes.empty(); }

    template<typename T>
    bool Tree<T>::SetParent(const std::shared_ptr<T>& data, const std::shared_ptr<T>& parentData) {
            Node* node = FindNode(data.get());
            Node* parent = FindNode(parentData.get());
            if (!node || (parentData && !parent)) return false;
            if (node->parent == parent) return true;

            for (Node* ancestor = parent; ancestor; ancestor = ancestor->parent) {
                if (ancestor == node) return false;
            }

            // Add first so an allocation failure leaves the old relationship intact.
            if (parent) parent->children.push_back(node);
            if (node->parent) {
                auto& siblings = node->parent->children;
                siblings.erase(std::remove(siblings.begin(), siblings.end(), node), siblings.end());
            }
            node->parent = parent;
            return true;
        }

    template<typename T>
    std::vector<std::shared_ptr<T>> Tree<T>::GetChildrenOf(const std::shared_ptr<T>& data) const {
            std::vector<std::shared_ptr<T>> result;
            const Node* node = FindNode(data.get());
            if (!node) return result;
            result.reserve(node->children.size());
            for (const Node* child : node->children) result.push_back(child->data);
            return result;
        }

    template<typename T>
    typename Tree<T>::Node* Tree<T>::FindNode(const T* data) const noexcept {
            if (!data) return nullptr;
            for (const auto& node : m_nodes) {
                if (node->data.get() == data) return node.get();
            }
            return nullptr;
        }

}
