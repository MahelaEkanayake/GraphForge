#include <iostream>
#include <memory>
#include <string>

// ============================================================
// Graph Node
// ============================================================

class GraphNode
{
private:
    std::string name_;

    // Parent owns its child.
    std::shared_ptr<GraphNode> child_;

    // Child observes its parent without owning it.
    std::weak_ptr<GraphNode> parent_;

public:
    explicit GraphNode(const std::string& name)
        : name_(name)
    {
        std::cout << "[CONSTRUCTOR] "
                  << name_ << '\n';
    }

    ~GraphNode()
    {
        std::cout << "[DESTRUCTOR] "
                  << name_ << '\n';
    }

    void set_child(const std::shared_ptr<GraphNode>& child)
    {
        child_ = child;
    }

    void set_parent(const std::shared_ptr<GraphNode>& parent)
    {
        parent_ = parent;
    }

    std::shared_ptr<GraphNode> lock_parent() const
    {
        return parent_.lock();
    }

    const std::string& get_name() const noexcept
    {
        return name_;
    }
};


// ============================================================
// Main
// ============================================================

int main()
{
    std::cout << "=== Create Graph Nodes ===\n";

    auto parent = std::make_shared<GraphNode>("Parent");

    auto child = std::make_shared<GraphNode>("Child");


    // --------------------------------------------------------
    // 1. Establish Relationships
    // --------------------------------------------------------

    std::cout << "\n=== Establish Relationships ===\n";

    parent->set_child(child);

    child->set_parent(parent);

    std::cout << "Parent use_count: "
              << parent.use_count() << '\n';

    std::cout << "Child use_count: "
              << child.use_count() << '\n';


    // --------------------------------------------------------
    // 2. Access Parent Through weak_ptr
    // --------------------------------------------------------

    std::cout << "\n=== Access Parent Through weak_ptr ===\n";

    auto parent_reference = child->lock_parent();

    if (parent_reference)
    {
        std::cout << "Parent is alive: "
                  << parent_reference->get_name() << '\n';

        std::cout << "Parent use_count: "
                  << parent.use_count() << '\n';
    }

    // Release the temporary shared ownership.
    parent_reference.reset();

    std::cout << "Parent use_count after releasing lock: "
              << parent.use_count() << '\n';


    // --------------------------------------------------------
    // 3. Release External Parent Ownership
    // --------------------------------------------------------

    std::cout << "\n=== Release Parent Ownership ===\n";

    parent.reset();

    std::cout << "Parent shared_ptr released\n";


    // --------------------------------------------------------
    // 4. Check Whether Parent Still Exists
    // --------------------------------------------------------

    std::cout << "\n=== Check Parent Lifetime ===\n";

    auto expired_parent = child->lock_parent();

    if (expired_parent)
    {
        std::cout << "Parent still exists: "
                  << expired_parent->get_name() << '\n';
    }
    else
    {
        std::cout << "Parent no longer exists\n";
    }


    // --------------------------------------------------------
    // 5. Release Final Child Ownership
    // --------------------------------------------------------

    std::cout << "\n=== Release Child Ownership ===\n";

    child.reset();

    std::cout << "Child shared_ptr released\n";


    // --------------------------------------------------------
    // 6. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}