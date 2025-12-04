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
