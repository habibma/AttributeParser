# Attribute Parser – HackerRank Challenge

## 📌 Problem Overview

This challenge is about parsing a simplified markup language called HRML (HackerRank Markup Language).

- Each line of input represents either an opening tag (with optional attributes) or a closing tag.

- Attributes are given in the form:
``` ini
attr_name = "value"
```

- Queries ask for the value of an attribute using a format like:
```
tag1.tag2~attr_name
```
which means: look for attr_name in tag2, which is nested inside tag1.

If the attribute exists → return its value.
Otherwise → return Not Found!.

## 🛠️ My Approach

I designed a custom data structure with detailed comments for learners:

1. **Structs**
- attr: represents an attribute (name–value pair).
- node: represents one tag, holding:
    - tag_name
    - list of attributes
    - path (the full path in the hierarchy, e.g. tag1.tag2).
2. **Stack for Hierarchy**
- I used a vector<string> tag_stack to keep track of currently open tags.
- When encountering an opening tag → push it.
- When encountering a closing tag → pop it.
- The stack content builds the path (like tag1.tag2.tag3).
3. **Parsing Lines**
- I wrote a function line_parser() that:
    - Extracts the tag name.
    - Builds the full path based on the current stack.
    - Extracts attributes into attr structs and attaches them to the node.
    - Stores the completed node into a doc vector.
4. **Handling Queries**
- Each query string is split into two parts:
    - path (before ~).
    - attr_name (after ~).
- I search through the doc vector for a node with the same path.
- If found, search inside its attributes for the requested key.
- Print the value if found, otherwise "Not Found!".

## 📂 Project Structure

``` bash
AttributeParser/
 ├── src/
 │    └── attribute_parser.cpp   # Main solution with detailed comments
 ├── examples/
 │    └── sample_input.txt       # Example test case
 └── README.md                   # This file
```

## ▶️ How to Run
```bash
g++ src/attributeParser.cpp -o attribute_parser
./attribute_parser < examples/sample_input.txt
```

## 📖 Example

**Input**
``` php-template
4 2
<tag1 value = "HelloWorld">
<tag2 name = "Name1">
</tag2>
</tag1>
tag1.tag2~name
tag1~value
```

**Output**
``` nginx
Name1
HelloWorld
```

## 💡 Key Takeaways

- I practiced parsing structured text in C++. 
- Learned to use stringstream, stacks (vector<string>), and string manipulation.
- This solution balances clarity for learners and demonstration of skills for recruiters.


## ✨ Why My Solution is Special

- ✅ Well-commented code: I intentionally wrote this with step-by-step comments.
    - Learners can follow the flow and understand parsing logic.
    - Recruiters can see I can explain my thought process clearly. 

- ✅ Custom data structure: Instead of relying on maps directly, I modeled tags explicitly with a node struct. 

- ✅ Readable approach: The use of a stack + vector of nodes makes the logic intuitiv