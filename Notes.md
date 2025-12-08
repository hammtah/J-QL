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
- [x] Error handling
- [ ] Fix printing
- [ ] Cmd line tool (json-parser file.json)
- [ ] Memory management(add destructors or smrt ptrs)
- [ ] Add performance enhancement using Cpp things
- [ ] Complete grammar verfication(\u,etc), and test edge cases
- [ ] Add features (from json to DOM, XML Or to a custom DataStructure)
- [x] Add column to token
- Add lexical errors
- [x] Add synchronization
- 
## Ideas & Improvements
- I've appreciated so much the idea of having a tool that lets you communicate with a json file like you'll do with SQL in DBs, 
so you can get data, test data validity, and even filter or play with data. This is so helpful when dealing with json files, tools like postman, etc,
can give you that (i guess) but very manually. 
- So the tool is inspired somehow from 'jq', but it will be so simpler and have just the minimal that can be useful for someone who wants 
to perform some basic data validation, testing, previewing, etc.
- I think it will be an interactive kind of bash, we can make web version for showing AST later.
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