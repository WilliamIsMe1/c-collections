# c-collections

A collection of low-overhead, customizable, and easy-to-use collections for use in C.

## Installation

We are yet to provide an installation script.

## Inclusion

Use FetchContent in CMake

TODO: provide copypastable snippet

## Usage

The library is structured to allow for easy usage and to be extremely customizable.

The library provides the following structures:

### Hash table

The hash table is an associative array that achieves close to O(1) lookup times (in a table with little collisions) and O(1) insertion times by utilizing hash functions.

NOTE: A bad hash function can tank a table's performance, and can take lookip and insertion times to O(n) where n is the size of the table.

To create a hash table, you need several things: a hash function, a key comparator, an allocator, and optionally, a copier function for the keys and values. However, the table does provide some good generic defaults for each of these. You must also choose a modulus that must be a power of two. With all of these you can call the appropriate creation function, and the one we'll use to demonstrate (as it provides the defaults we want) is `create_hash_table`. You create space for the handle (as hash_table_t is an opaque structure), and then call your creation function and check the result.

c```
hash_table_t properties = nullptr; // typedef struct hash_table_t* hash_table_t
int result = create_hash_table(&properties, 128);

if (result != SUCCESS) {
    fprintf("Got error: %s", error_messages[result]);
}
```

With the table now created, you can place values within. Every time you try to place a value, you will be placing a `void*` inside. This choice is made to allow generics at the cost of type safety, so be careful. You will also be given a choice: do you want to pass ownership of the key and value, or retain ownership yourself? One caveat is that the table can only own values created by the same allocator that the table uses, or otherwise risk undefined behavior. Another caveat is that the value already on the hash table will be destroyed if the table already owns it, so if you wish to keep it, remove it first yourself.

TODO Finish this with insertion, removal, and retrieval.







