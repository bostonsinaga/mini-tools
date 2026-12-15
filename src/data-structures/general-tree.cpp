#ifndef __MINI_TOOLS__DATA_STRUCTURES__GENERAL_TREE_CPP__
#define __MINI_TOOLS__DATA_STRUCTURES__GENERAL_TREE_CPP__

#include "data-structures/general-tree.hpp"

namespace mini_tools {
namespace data_structures {

  void GeneralTree::xsetParent(GeneralTree *object) {
    if (parent) parent->removeChild(this);
    object->xaddChild(this);
  }

  void GeneralTree::xaddChild(GeneralTree *object) {
    if (children) children->xaccept(object);
    children = object;
    object->level = level + 1;
    object->parent = this;
  }

  size_t GeneralTree::numberOfChildren() {
    if (children) return children->number();
    else return 0;
  }

  bool GeneralTree::hasChild(GeneralTree *child) {
    if (children) return children->has(child);
    return false;
  }

  bool GeneralTree::setParent(GeneralTree *object) {
    if (object) {
      xsetParent(object);
      return true;
    }
    return false;
  }

  bool GeneralTree::addChild(GeneralTree *object) {
    if (object) {
      xaddChild(object);
      return true;
    }
    return false;
  }

  bool GeneralTree::removeChild(GeneralTree *child) {
    if (hasChild(child)) {
      child->destroy();
      return true;
    }
    return false;
  }

  bool GeneralTree::releaseChild(GeneralTree *child) {
    if (hasChild(child)) {
      child->detach();
      return true;
    }
    return false;
  }

  bool GeneralTree::movePointer(CR_INT steps) {
    if (children && !children->alone()) {
      if (steps < 0) {
        for (int i = 0; i < std::abs(steps); i++) {
          children = static_cast<GeneralTree*>(children->prev());
        }
      }
      else for (int i = 0; i < steps; i++) {
        children = static_cast<GeneralTree*>(children->next());
      }

      return true;
    }

    return false;
  }

  bool GeneralTree::setPointer(GeneralTree *child) {
    if (hasChild(child)) {
      children = static_cast<GeneralTree*>(child);
      return true;
    }
    return false;
  }

  bool GeneralTree::resetPointer() {
    if (children) {
      children = static_cast<GeneralTree*>(children->head());
      return true;
    }
    return false;
  }

  bool GeneralTree::cleanChildren() {
    if (children && !LinkedList::Metadata::iteratings[start]) {
      children->xannihilate();
      children = nullptr;
      return true;
    }
    return false;
  }

  void GeneralTree::traverse(
    CR<Callback> callback,
    CR<DIRECTION> direction
  ) {
    LinkedList::Metadata::iteratings[start] = true;
    GeneralTree *el = static_cast<GeneralTree*>(neighbors[direction]);

    if (children) children->traverse(callback, direction);
    callback(this);

    while (el && el != this) {

      if (el->children) {
        el->children->traverse(callback, direction);
      }

      callback(el);
      el = static_cast<GeneralTree*>(el->neighbors[direction]);
    }

    LinkedList::Metadata::iteratings[start] = false;
  }

  void GeneralTree::bubble(CR<Callback> callback) {
    LinkedList::Metadata::iteratings[start] = true;
    GeneralTree *el = this;

    while (el && callback(el)) {
      el = el->parent;
    }

    LinkedList::Metadata::iteratings[start] = false;
  }

  GeneralTree *GeneralTree::getRoot() {
    GeneralTree *el = this;
    while (el->parent) el = el->parent;
    return el;
  }

  /** OVERRIDES */

  void GeneralTree::detach() {

    if (parent) {
      if (parent->children->alone()) {
        parent->children = nullptr;
      }

      parent = nullptr;
    }

    LinkedList::detach();
  }

  void GeneralTree::join(LinkedList *object) {
    if (object) {
      LinkedList::xjoin(object);
      static_cast<GeneralTree*>(object)->xsetParent(parent);
    }
  }

  void GeneralTree::accept(LinkedList *object) {
    object->join(this);
  }

  void GeneralTree::destroy() {
    if (!LinkedList::Metadata::iteratings[start]) {
      if (parent && parent->children->alone()) {
        parent->children = nullptr;
      }

      if (children) children->xannihilate();
      LinkedList::destroy();
    }
  }

  // postorder traversal
  void GeneralTree::xannihilate() {

    LinkedList::Metadata::unreg(start);
    GeneralTree *el = static_cast<GeneralTree*>(neighbors[RIGHT]);

    // vertically and horizontally recursive deletion
    while (el && el != this) {
      if (el->children) el->children->xannihilate();
      GeneralTree *newEl = static_cast<GeneralTree*>(el->neighbors[RIGHT]);
      delete el;
      el = newEl;
    }

    if (children) children->xannihilate();
    delete this;
  }

  void GeneralTree::annihilate() {
    if (!LinkedList::Metadata::iteratings[start]) {
      if (parent) parent->children = nullptr;
      xannihilate();
    }
  }
}}

#endif // __MINI_TOOLS__DATA_STRUCTURES__GENERAL_TREE_CPP__