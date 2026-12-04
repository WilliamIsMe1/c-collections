#ifndef COLLECTIONS_VECTOR_H
#define COLLECTIONS_VECTOR_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief An infinitely expandable generic list container that is backed by an array of `struct
 * vector_entry_t`'s.
 *
 * Lookup is expected to be O(1), while removal is O(n). Insertion beyond index based assignment is
 * expected to be O(n), but right now it is not a currently implemented functionality.
 *
 * The vector can be customized through the use of custom allocators and copier functions, the latter
 * of which does not need to be supplied if you wish for copying to be an unsupported operation of the
 * table.
 *
 * Ownership of pointers is decided on a case by case basis, and every entry is of two states: owned
 * by the vector, and owned by the user. A unique limitation is that every single pointer must be
 * allocated by the same allocator as the vector if the vector is to manage the lifetime of the
 * pointer.
 *
 * Any table that was created by `copy_vector` automatically owns every entry that was in the old
 * table, as no record exists of the copied generics except for the inside of the table.
 *
 * @note Parallel read and parallel write is naturally threadsafe except for from the same entries at
 * the same time.
 * @note Appending and removal is not threadsafe at all.
 *
 * @see struct allocator_t
 * @see create_vector
 * @see create_vector_pro
 * @see create_vector_ex
 * @see create_vector_pro_ex
 *
 * @author William Bailey
 */
struct vector_t;
/**
 * @brief Handle to the opaque struct that is `struct vector_t`
 *
 * @see struct vector_t
 */
typedef PTR(struct vector_t) vector_t;

/**
 * @brief Represents an entry in the vector
 */
struct vector_entry_t {
    generic_t data;
    bool vector_owns_data;
};

// Create
/**
 * @brief Creates a vector and places it at `*dest`.
 *
 * Allocates the memory for a vector with zero entries, a given allocator, copier, and a given initial
 * capacity. To ensure the existence of a new vector, callers should check the returned code against
 * SUCCESS and if the two are not equal, respond accordingly.
 *
 * @param[out] dest A pointer to the storage location of a handle to the new hash table
 * @param allocator The custom allocator used by the vector to dynamically allocate memory
 * @param copier The copier function for the vector during the `copy_vector` function, or `nullptr` if
 * copying is not supported
 * @param initial_capacity The initial size of the backing array in `struct vector_entry_t`'s
 * @return The status code of the operation, which can be `CANT_ALLOCATE`, `NULL_POINTER_ENCOUNTERED`,
 * `SUCCESS`, `INVALID_ARGUMENT`, and `INVALID_ALLOCATOR`.
 */
int create_vector_pro_ex(PTR(vector_t) dest, struct allocator_t allocator, copier_ft copier, size_t initial_capacity);
/**
 * @brief A convenience function to create a vector with a default allocator, no copier, and an
 * initial capacity of 10.
 *
 * @param[out] dest A pointer to the storage location of a handle to the new hash table
 * @return The status code of the operation, which can be `SUCCESS`, `NULL_POINTER_ENCOUNTERED`, or
 * `CANT_ALLOCATE`.
 *
 * @note Not threadsafe due to unsafe system allocator.
 * @note Copying of any sort is invalid.
 */
int create_vector(PTR(vector_t) dest);
/**
 * @brief A convenience function to create a vector with an initial capacity of 10 and a supplied
 * allocator and copy function.
 *
 * @param[out] dest A pointer to the storage location of a handle to the new hash table
 * @param allocator The custom allocator used by the vector to dynamically allocate memory
 * @param copier The copier function for the vector during the `copy_vector` function, or `nullptr` if
 * copying is not supported
 * @return The status code of the operation, which can be `SUCCESS`, `CANT_ALLOCATE`,
 * `NULL_POINTER_ENCOUNTERED`, `INVALID_ARGUMENT`, or `INVALID_ALLOCATOR`.
 *
 * @note Copier is optional.
 */
int create_vector_pro(PTR(vector_t) dest, struct allocator_t allocator, copier_ft copier);
/**
 * @brief A convenience function to create a vector with a supplied initial capacity and the default
 * system allocator, along with no copier.
 *
 * @param[out] dest A pointer to the storage location of a handle to the new hash table
 * @param initial_capacity
 * @return The status code of the operation, which can be `SUCCESS`, `NULL_POINTER_ENCOUNTERED`,
 * `CANT_ALLOCATE`, or `INVALID_ARGUMENT`.
 *
 * @note Not threadsafe due to unsafe system allocator.
 * @note Copying of any sort is invalid.
 */
int create_vector_ex(PTR(vector_t) dest, size_t initial_capacity);
/**
 * @brief Copy a vector and all elements therein
 *
 * Creates a deep copy of a vector that owns all newly created copies of the source's elements. All
 * new entries are owned by the new vector automatically and are freed by the vector's allocators upon
 * call of `free_vector`. Some copiers cannot be copied due to lack of copier functions, which causes
 * this function to return `UNSUPPORTED_OPERATION`.
 *
 * @param[out] dest A pointer to the storage location of a handle to the new hash table
 * @param src The vector to copy
 * @return The status code of the operation, which can be `SUCCESS`, `NULL_POINTER_ENCOUNTERED`,
 * `UNSUPPORTED_OPERATION`, or `CANT_ALLOCATE`.
 */
int copy_vector(PTR(vector_t) dest, vector_t src);

// Read
/**
 * @brief Retrieves an item from vector and stores it at `*dest`.
 *
 * Lookup times are O(1). Bounds checking is employed.
 *
 * @param src The vector to retrieve an entry from
 * @param index The index of the entry to retrieve
 * @param[out] dest A pointer to where the entry should be stored
 * @return The status code of the operation, which can be `SUCCESS`, `NULL_POINTER_ENCOUNTERED`, or
 * `OUT_OF_BOUNDS`.
 */
int get_from_vector(vector_t src, size_t index, PTR(struct vector_entry_t) dest);
/**
 * @brief Retrieves the size of the vector and stores it at `*dest*.
 *
 * Returns, through a pointer, the size of the vector, or how many elements are currently stored.
 *
 * @param src The vector whose size is in question
 * @param[out] dest A pointer to where the size should be stored
 * @return The status code of the operation, which can be `SUCCESS` or `NULL_POINTER_ENCOUNTERED`.
 */
int get_size_of_vector(vector_t src, PTR(size_t) dest);
/**
 * @brief Retrieves the capacity of the vector and stores it at `*dest*.
 *
 * Returns, through a pointer, the capacity of the vector, or how many elements the vector can
 * contain.
 *
 * @param src The vector whose capacity is in question
 * @param[out] dest A pointer to where the capacity should be stored
 * @return The status code of the operation, which can be `SUCCESS` or `NULL_POINTER_ENCOUNTERED`.
 */
int get_capacity_of_vector(vector_t src, PTR(size_t) dest);

// Update
/**
 * @brief Places an entry inside of the vector.
 *
 * Replaces (not inserts) the item at the index with the new entry, freeing up the memory involved if
 * it was owned by the vector.
 *
 * @param dest The vector to modify
 * @param index The index to change
 * @param src The entry to insert
 * @return The status code of the operation, which can be `SUCCESS`, `NULL_POINTER_ENCOUNTERED`, and
 * `OUT_OF_BOUNDS`.
 *
 * @note The vector NEVER takes ownership of `nullptr`.
 */
int put_in_vector(vector_t dest, size_t index, struct vector_entry_t src);
/**
 * @brief Places multiple entries in bulk inside of a vector, transferring ownersip of all
 * simultaneously.
 *
 * Copies over the pointers from the source array and one by one places them as entries inside the
 * vector, marking them as owned depending on the variable `transfer_ownership`.
 *
 * @param dest The vector to modify
 * @param dest_offset The index to start replacing at
 * @param size The size of the data being transferred, in units of `sizeof(generic_t)`
 * @param src The source array, as a pointer
 * @param src_offset The offset from the source array to start at
 * @param transfer_ownership Whether the pointers in the array are now all owned by the vector after
 * the operation
 * @return The status code of the operation, which can be `SUCCESS`, `NULL_POINTER_ENCOUNTERED`, or
 * `OUT_OF_BOUNDS`.
 *
 * @note The integrity of the src array is a responsibility laid solely on the user.
 * @note The vector NEVER takes ownership of `nullptr`.
 */
int putv_in_vector(vector_t dest, size_t dest_offset, size_t size, ARR(generic_t) src, size_t src_offset, bool transfer_ownership); // Bulk operations here make me question the effectiveness of the current ownership system
/**
 * @brief Appends a new value to the vector.
 *
 * Appends a `generic_t` value to the vector, optionally transferring ownership, and allocating new
 * memory if necessary.
 *
 * @param dest The vector to append data to
 * @param src The data to append
 * @param owns_data Whether the ownership should be transferred to the vector
 * @return The status code of the operation, which can be `SUCCESS`, `NULL_POINTER_ENCOUNTERED`, or
 * `CANT_ALLOCATE`.
 *
 * @note To transfer ownership, the source value must be allocated with the same allocator as the
 * vector uses.
 * @note The vector NEVER takes ownership of `nullptr`.
 */
int append_to_vector(vector_t dest, generic_t src, bool owns_data); // TODO IS INCONSISTENT WITH `put_in_vector`
/**
 * @brief Appends multiple new values to the vector.
 *
 * Appends the elements of an array of type `generic_t` to the vector, optionally transferring
 * ownership in bulk and allocating new memory if necessary.
 *
 * @param dest The vector to append data to
 * @param size The size of the array of data to append
 * @param src The data to append
 * @param src_offset The offset from the src array pointer to start appending from
 * @param transfer_ownership Whether the ownership should be transferred to the vector
 * @return
 *
 * @note The integrity of the src array is a responsibility laid solely on the user.
 * @note The vector NEVER takes ownership of `nullptr`.
 */
int appendv_to_vector(vector_t dest, size_t size, ARR(generic_t) src, size_t src_offset, bool transfer_ownership);
/**
 * @brief Reserves memory for a new minimum capacity.
 *
 * Calls the `realloc` function to expand the vector's storage capacity to meet a new minimum.
 *
 * @param dest The vector to expand or reserve space for
 * @param new_minimum_capacity The new minimum capacity (counted in entries)
 * @return The status code of the operation, which can be `SUCCESS`, `NULL_POINTER_ENCOUNTERED`, or
 * `CANT_ALLOCATE`.
 *
 * @note If `new_minimum_capacity < dest->capacity`, nothing changes.
 */
int reserve_vector(vector_t dest, size_t new_minimum_capacity);
/**
 * @brief Shrinks the vector to meet a new maximum capacity.
 *
 * Calls the `realloc` function to shrink the vector's storage capacity to meet a new maximum.
 *
 * @param dest The vector to shrink
 * @param new_maximum_capacity The new maximum capacity (counted in entries)
 * @return The status code of the operation, which can be `SUCCESS`, `NULL_POINTER_ENCOUNTERED`,
 * `CANT_ALLOCATE`, or `INVALID_ARGUMENT`.
 *
 * @note If `new_maximum_capacity < dest->size`, returns INVALID_ARGUMENT.
 * @note Never assume that the `realloc` call will work.
 */
int shrink_vector(vector_t dest, size_t new_maximum_capacity);

// Delete
/**
 * @brief Removes an element from the vector, either freeing its memory or transferring ownership to
 * the caller.
 *
 * Finds the element at the index specified, and depending on the argument `return_value`, either
 * frees its memory (if the vector owns the data) or places the value at `*dest`. It then shifts the
 * elements after the index down to fill the space left behind.
 *
 * @param src The vector to remove the element from
 * @param index The index to remove at
 * @param dest Where to place the element if the caller wants ownership
 * @param return_value Whether to return the value instead of merely deleting it
 * @return The status code of the operation, which can be `SUCCESS`, `NULL_POINTER_ENCOUNTERED`, or
 * `OUT_OF_BOUNDS`.
 *
 * @note I am aware that it does not come with an insert operation and that is soon to change.
 */
int remove_from_vector(vector_t src, size_t index, PTR(generic_t) dest, bool return_value);
/**
 * @brief Frees the vector and the memory owned by the vector.
 *
 * Frees the vector given, the associated memory, and all elements that are owned by the vector. Also
 * sets the handle to `nullptr` to prevent use-after-free.
 *
 * @param vector The pointer to the vector's handle, which will be zeroed upon success.
 * @return The status code of the operation, which can be `SUCCESS` or `NULL_POINTER_ENCOUNTERED`.
 */
int free_vector(PTR(vector_t) vector);

#ifdef __cplusplus
}
#endif

#endif //COLLECTIONS_VECTOR_H
