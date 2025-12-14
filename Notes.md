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
- I think it will be an interactive kind of bash (REPL), we can make web version for showing AST later.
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