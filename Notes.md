## Grammar
object -> {members} | {}
members -> member | member,members
member-> string:value
array -> [elements] | []
elements-> value | value,elements
value -> string | object | array | number | "null" | "true" | "false"

## LL Grammar 
object -> {object'
object' -> members} | }
members -> member member'
member' -> ,members | epsilon
member-> string:value
array -> [array'
array' -> elements] | ]
elements -> value elements'
elements' -> ,elements | epsilon
value -> string | object | array | number | "null" | "true" | "false"

## TODO 
- [ ] Memory management(add destructors or smrt ptrs)
- [ ] Complete grammar verfication(\u,etc), and test edge cases
- [x] Error handling
- [x] Add column to token
- [x] Add lexical errors
- [x] Add synchronization
- [ ] Fix printing
- [ ] Cmd line tool (json-parser file.json)
- [ ] Add performance enhancement using Cpp things
- [ ] Add features (from json to DOM, XML Or to a custom DataStructure)
- 
## Ideas & Improvements
- I've appreciated so much the idea of having a tool that lets you communicate with a json file like you'll do with SQL in DBs, 
so you can get data, test data validity, and even filter or play with data. This is so helpful when dealing with json files, tools like postman, etc,
can give you that (i guess) but very manually. 
- So the tool is inspired somehow from 'jq', but it will be so simpler and have just the minimal that can be useful for someone who wants 
to perform some basic data validation, testing, previewing, etc.
- I think it will be an interactive kind of bash(REPL), we can make web version for showing AST later.
- Later on we can also get inspired by PL/SQL and make it easier for developer so that he can make procedures, functions to automate 
tests and previewing.
- We can also add transformations from json to other things, like XML
```
jparse file.json
> print
    {
        "user": 123
    }
> select name from user where id > 13
    {
        "name": "Ali"
    }
```

## Roadmap 
1. Define the Grammar for the Query language
2. Make the scanner, parser
3. Make the semantic analyzer
4. Make helpers to manipulate json AST
5. Implement the interpreter for the Query language
6. Error handling
7. Improvements

| Func                                             | Days | Pilot | Done |
|--------------------------------------------------|------|-------|------|
| Define the Grammar for the Query language        | 2    |       | 0%   |
| Make the scanner, parser                         | 2    |       | 0%   |
| Make the semantic analyzer                       | 3    |       | 0%   |
| Make helpers to manipulate json AST              | 4    |       | 0%   |
| Implement the interpreter for the Query language | 4    |       | 0%   |
| Error handling                                   | 2    |       | 0%   |
| Add Hints in cmd (docker-cli inspired)           |      |       |      |


extraction of fields array[5], object.user.id
students.get(name, age).as("{Fullname, Age}")
array filtering filter fields user["id"]->where(id>3)

get data, get data with my specific form
Filter strings using patterns (select name where name like 'ah*')
Filter arrays
Aggregations for arrays
get multiple elements user[*].name or user.name
Check existence of an element user.name? 
make multiple filters students where age > 18 and name != "Ali"
Sorting
## KIND OF SERIOUS ROADMAP
### STEP 0: What should the language offers
access value in objects using key
access value in arrays using index
chain access
query return collection of values
### STEP 1: Conception
what is a query conceptually? 
     a query is a sequence of navigation steps where each step takes a set of nodes(json AST nodes) as 
input and produces a set of nodes as output(we've said set of nodes because of the future features like wildcards and filters)
Choosing the style of the query language.
     There are many styles (path-based, expression-based, function-based) but for simplicity we will go with path-based style, also 
this mirrors the json tree structure, and also this feet with our conception of what is a query.
#### Grammar design
query-> step+
step        -> field | array_index | object_index
array_index -> "[" NUMBER "]"
object_index-> "[" STRING "]"
field       -> IDENTIFIER
     
Tokens : NUMBER, IDENTIFIER, STRING, LBRACKET, RBRACKET, DOT


### TODO 
- [x] Add cmd autocompletion
     - needs fixes
- [ ] Add Variables
- [ ] fix printing
- [ ]  show type of the suggestion
- [ ]  show number of elements of a suggestion
- [ ] add error handling
- [ ] refactor code(RAI, design paterns, documentation&comments)
### TOLEARN
fix polymorphism
RAI
DP
### Cmd Autocompletion
#### Static completion
Input:
- current line
- cursor position
Output:
- list of possible completions
---
Containers run as root so it's better to create a normal user and run the program as that user. 