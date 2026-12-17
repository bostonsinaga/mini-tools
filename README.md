# mini-tools
**__My collection of frequently reused algorithms, data-structures, and utilities__**

## This Tool Consists of 3 Main Parts:
  * __data-structures__
    - _general-tree_
    - _linked-list_
  * __algorithms__
    - _number-sequence_
    - _round-robin_
    - _sorters_
      + _bubble_
      + _comb_
      + _insertion_
      + _merge_
      + _quick_
      + _selection_
  * __utils__
    - _booleanizer_
    - _cli-parser_
    - _file-tool_
    - _pair-tool_
    - _printer_
    - _random-words_
    - _scanner_
    - _str-tool_
    - _timer_
    - _vec-tool_

## How to Install:
* **Pre-built Binary:**
  1. Open release page
  2. Download the latest bundled zip
  3. Extract folder ```mini-tools``` into your project
  4. Then register it into your ```CMakeLists.txt```
      ```txt
        cmake_minimum_required(VERSION 3.20)
        set(CMAKE_CXX_STANDARD 20)
        set(CMAKE_CXX_STANDARD_REQUIRED ON)
        project(MyProject)

        add_library(mini-tools STATIC IMPORTED)

        set_target_properties(mini-tools PROPERTIES
          IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/mini-tools/lib/libmini-tools.a"
          INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/mini-tools/includes"
        )

        add_executable(MyProgram main.cpp)
        target_link_libraries(MyProgram PRIVATE mini-tools)
      ```
  5. Or you can directly use this GCC command instead:\
      ```g++ main.cpp -Imini-tools/includes -Lmini-tools/lib -lmini-tools -o MyProgram```

* **Build with CMake:**
  1. Clone repo or download repo zip
  2. Open terminal and run these commands:
    + _Linux_
      ```sh
        cd build-scripts/linux
        sh build.sh
        sh compile.sh
      ```
    + _Windows_
      ```cmd
        cd build-scripts/windows
        build.cmd
        compile.cmd
      ```

## Examples of Use:
* **Data Structure**
```cpp
#include "mini-tools.hpp"

int main() {
  // initializations
  mt_ds::GeneralTree
    *root = new mt_ds::GeneralTree(),
    *childA = new mt_ds::GeneralTree(),
    *childB = new mt_ds::GeneralTree(),
    *grandchildA1 = new mt_ds::GeneralTree(),
    *grandchildA2 = new mt_ds::GeneralTree(),
    *grandchildB1 = new mt_ds::GeneralTree(),
    *grandchildB2 = new mt_ds::GeneralTree();

  // connections
  root->addChild(childA);
  root->addChild(childB);
  childA->addChild(grandchildA1);
  childA->addChild(grandchildA2);
  childB->addChild(grandchildB1);
  childB->addChild(grandchildB2);

  // traverse from root down to leaf
  root->traverse([](mt_ds::LinkedList *current)->bool {
    /* your logic here */
    return true;
  });

  root->destroy();
  return 0;
}
```

* **Sorter Algorithm**
```cpp
#include "mini-tools.hpp"

int main() {
  mt_alg::sorters::ORDER_ENUM order = mt_alg::sorters::ORDER_ASCENDING;

  mt::VEC_PAIR2<int, std::string> messy {
    { 4, "Four" },
    { 3, "Three" },
    { 1, "One" },
    { 5, "Five" },
    { 2, "Two" },
  };

  // using quick sort
  mt_alg::sorters::Quick<int, std::string>::solve(messy, order);

  return 0;
}
```

* **Utility**
```cpp
#include "mini-tools.hpp"

int main() {
  mt::VEC_STR vecA {
    "Lorem", "ipsum", "dolor"
  };

  mt::VEC_STR vecB {
    "sit", "amet", "consectetur"
  };

  // join vector A & B into C
  mt::VEC_STR vecC = mt_uti::VecTool<std::string>::joinCut(
    vecA, vecB,
    true // needShrink
  );

  return 0;
}
```
