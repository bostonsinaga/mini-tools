#ifndef __MINI_TOOLS__DATA_STRUCTURES__GENERAL_TREE_HPP__
#define __MINI_TOOLS__DATA_STRUCTURES__GENERAL_TREE_HPP__

#include "types.hpp"
#include "data-structures/linked-list.hpp"

namespace mini_tools {
namespace data_structures {

  /**
   * You can inherit from this class to create
   * what is generally referred to as a Node.
   */
  class GeneralTree : public LinkedList {
  private:
    size_t level = 0;

    GeneralTree *parent = nullptr,
      *children = nullptr;

    void xsetParent(GeneralTree *object);
    void xaddChild(GeneralTree *object);
    void xannihilate();

  public:
    size_t getLevel() { return level; }
    size_t numberOfChildren();

    GeneralTree *getRoot();
    GeneralTree *getParent() { return parent; }
    GeneralTree *getChildren() { return children; }
    bool hasChild(GeneralTree *child);

    virtual bool setParent(GeneralTree *object);
    virtual bool addChild(GeneralTree *object);
    virtual bool removeChild(GeneralTree *child);
    virtual bool releaseChild(GeneralTree *child);
    virtual bool cleanChildren();

    /**
     * Move left or right by a number of steps
     * to select a linked list node (the children).
     */
    virtual bool movePointer(CR_INT steps);

    // change children address
    virtual bool setPointer(GeneralTree *child);
    virtual bool resetPointer();

    // iterate through child nodes until reaching the leaves
    virtual void traverse(
      CR<Callback> callback,
      CR<DIRECTION> direction = RIGHT
    );

    // iterate from here to the root without visiting neighbors
    virtual void bubble(CR<Callback> callback);

    /** Override behavior through parent-child relationship configuration */

    void detach() override;
    void join(LinkedList *object) override;
    void accept(LinkedList *object) override;

    // delete this and its children vertically and horizontally
    void destroy() override;

    // delete this and the neighbors vertically and horizontally
    void annihilate() override;
  };
}}

#endif // __MINI_TOOLS__DATA_STRUCTURES__GENERAL_TREE_HPP__