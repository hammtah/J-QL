## Grammar
object -> {members} | {}
members -> member | member,members
member-> string:value
array -> [elements] | []
elements-> value | value,elements
value -> string | object | array | number | "null" | "true" | "false"

## LL Grammar
- [ ] TODO Remove ambiguity, left recursion, make it left factored