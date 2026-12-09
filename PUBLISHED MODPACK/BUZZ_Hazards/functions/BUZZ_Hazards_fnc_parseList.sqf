// Parse list
params [["_value", "", [""]]];
(_value splitString (", ;""'[]" + toString [9, 10, 13])) apply {toLower _x}
