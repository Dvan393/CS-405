// Derek Van Zandt
// CS-405: Secure Coding
// Module 4 Milestone: Unit Testing
//
// Uncomment the next line to use precompiled headers
#include "pch.h"
#include <algorithm>
#include <stdexcept>
// uncomment the next line if you do not use precompiled headers
//#include "gtest/gtest.h"
//
// the global test environment setup and tear down
// you should not need to change anything here
class Environment : public ::testing::Environment
{
public:
    ~Environment() override {}

    // Override this to define how to set up the environment.
    void SetUp() override
    {
        //  initialize random seed
        srand(time(nullptr));
    }

    // Override this to define how to tear down the environment.
    void TearDown() override {}
};

// create our test class to house shared data between tests
// you should not need to change anything here
class CollectionTest : public ::testing::Test
{
protected:
    // create a smart point to hold our collection
    std::unique_ptr<std::vector<int>> collection;

    void SetUp() override
    { // create a new collection to be used in the test
        collection.reset(new std::vector<int>);
    }

    void TearDown() override
    { //  erase all elements in the collection, if any remain
        collection->clear();
        // free the pointer
        collection.reset(nullptr);
    }

    // helper function to add random values from 0 to 99 count times to the collection
    void add_entries(int count)
    {
        assert(count > 0);
        for (auto i = 0; i < count; ++i)
            collection->push_back(rand() % 100);
    }
};

// When should you use the EXPECT_xxx or ASSERT_xxx macros?
// Use ASSERT when failure should terminate processing, such as the reason for the test case.
// Use EXPECT when failure should notify, but processing should continue

// Test that a collection is empty when created.
// Prior to calling this (and all other TEST_F defined methods),
//  CollectionTest::StartUp is called.
// Following this method (and all other TEST_F defined methods),
//  CollectionTest::TearDown is called
TEST_F(CollectionTest, CollectionSmartPointerIsNotNull)
{
    // is the collection created
    ASSERT_TRUE(collection);

    // if empty, the size must be 0
    ASSERT_NE(collection.get(), nullptr);
}

// Test that a collection is empty when created.
TEST_F(CollectionTest, IsEmptyOnCreate)
{
    // is the collection empty?
    ASSERT_TRUE(collection->empty());

    // if empty, the size must be 0
    ASSERT_EQ(collection->size(), 0);
}

/* Comment this test out to prevent the test from running
 * Uncomment this test to see a failure in the test explorer */
//TEST_F(CollectionTest, AlwaysFail)
//{
//    FAIL();
//}

// TODO: Create a test to verify adding a single value to an empty collection
// Positive test- Checks that we can add one entry to the collection
TEST_F(CollectionTest, CanAddToEmptyVector)
{
    // Checks that the collection is empty
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    // adds an entry
    add_entries(1);

    // Checks that the collection is no longer empty and has one entry
    ASSERT_FALSE(collection->empty());
    ASSERT_EQ(collection->size(), 1);
}

// TODO: Create a test to verify adding five values to collection
// Positive test- Checks that we can add five entries to the collection
TEST_F(CollectionTest, CanAddFiveValuesToVector)
{
    // Checks that the collection is empty
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    // adds 5 entries
    add_entries(5);

    // Checks that the collection is no longer empty and has 5 entries
    ASSERT_FALSE(collection->empty());
    ASSERT_EQ(collection->size(), 5);
}

// TODO: Create a test to verify that max size is greater than or equal to size for 0, 1, 5, 10 entries
// Positive test- Checks that max size is never less than size at 0, 1, 5, and 10 entries
TEST_F(CollectionTest, MaxSizeGreaterThanOrEqualToSize)
{
    // Checks that the collection is empty.Covers 0 entry
    ASSERT_TRUE(collection->empty());
    EXPECT_LE(collection->size(), collection->max_size());

    // Loops through adding one entry at a time
    for (int i = 1; i <= 10; i++) {
        add_entries(1);

        // Checks 1, 5, and 10 entry
        if (i == 1 || i == 5 || i == 10) {
            // Checks that we are at the correct size and that it is less than the max size
            ASSERT_EQ(collection->size(), i);
            EXPECT_LE(collection->size(), collection->max_size());
        }
    }
}

// TODO: Create a test to verify that capacity is greater than or equal to size for 0, 1, 5, 10 entries
// Positive test- Checks that capacity is never smaller than size at 0, 1, 5, 10 entries
TEST_F(CollectionTest, CapacityGreaterThanOrEqualToSize)
{
    // Checks that the collection is empty. Covers 0 entry
    ASSERT_TRUE(collection->empty());
    EXPECT_LE(collection->size(), collection->capacity());

    // Loops through adding one entry at a time
    for (int i = 1; i <= 10; i++) {
        add_entries(1);

        // Checks 1, 5, and 10 entry
        if (i == 1 || i == 5 || i == 10) {
            // Checks that we are at the correct size and that it is less than the capacity
            ASSERT_EQ(collection->size(), i);
            EXPECT_LE(collection->size(), collection->capacity());
        }
    }
}

// TODO: Create a test to verify resizing increases the collection
// Positive Test- Checks that resizing increases the collection size
TEST_F(CollectionTest, ResizeIncrease)
{
    // Checks that the collection is empty
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    // Adds 10 entries
    collection->resize(10);

    EXPECT_FALSE(collection->empty());
    ASSERT_EQ(collection->size(), 10);
    
}

// TODO: Create a test to verify resizing decreases the collection
// Positive Test- resizes the collection by removing entries
TEST_F(CollectionTest, ResizeDecrease)
{
    // Checks that the collection is empty
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    // Adds 10 entries and confirms that they are added
    add_entries(10);
    ASSERT_FALSE(collection->empty());
    ASSERT_EQ(collection->size(), 10);

    // Shrinks the collection to 5
    collection->resize(5);

    EXPECT_FALSE(collection->empty());
    ASSERT_EQ(collection->size(), 5);
}

// TODO: Create a test to verify resizing decreases the collection to zero
// Positive Test- resizes the collection by removing all entries
TEST_F(CollectionTest, ResizeToZero)
{
    // Checks that the collection is empty
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    // Adds 10 entries and confirms they are added
    add_entries(10);
    ASSERT_FALSE(collection->empty());
    ASSERT_EQ(collection->size(), 10);

    // Shrinks the collection to 0
    collection->resize(0);

    EXPECT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);
}

// TODO: Create a test to verify clear erases the collection
// Positive Test- Checks that clear removes all entries
TEST_F(CollectionTest, ClearRemovesAllEntries)
{
    // Checks that the collection is empty
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    // Adds 10 entries and confirms they are added
    add_entries(10);
    ASSERT_FALSE(collection->empty());
    ASSERT_EQ(collection->size(), 10);

    // Clear out entire collection
    collection->clear();

    EXPECT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);
}

// TODO: Create a test to verify erase(begin,end) erases the collection
// Positive Test- Checks that erasing from begin to end empties the collection
TEST_F(CollectionTest, EraseRangeRemovesAllEntries)
{
    // Checks that the collection is empty
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    // Adds 10 entries and confirms they are added
    add_entries(10);
    ASSERT_FALSE(collection->empty());
    ASSERT_EQ(collection->size(), 10);

    // Erases the entire range leaving the collection empty
    collection->erase(collection->begin(), collection->end());

    EXPECT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);
}

// TODO: Create a test to verify reserve increases the capacity but not the size of the collection
// Positive Test- Checks that reserve raises the capacity but no the size
TEST_F(CollectionTest, ReserveIncreaseCapacityNotSize)
{
    // Checks that the collection is empty and capacity is zero
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);
    ASSERT_EQ(collection->capacity(), 0);

    // Reserves space for 10 entries
    collection->reserve(10);

    // Checks that the size is unchanged but the capacity increased
    EXPECT_EQ(collection->size(), 0);
    ASSERT_GE(collection->capacity(), 10);    

}

// TODO: Create a test to verify the std::out_of_range exception is thrown when calling at() with an index out of bounds
// NOTE: This is a negative test
// Negative Test- Checks that at() with a bad index throws an out of range exception
TEST_F(CollectionTest, AtThrowsOutOfRangeForInvalidIndex)
{
    // Checks that the collection is empty
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    // Checks that accessing a non existent index throws an exception
    ASSERT_THROW(collection->at(10), std::out_of_range);
}

// TODO: Create 2 unit tests of your own to test something on the collection - do 1 positive & 1 negative
// Positive Test- Checks that sort puts puts the collection in ascending order
TEST_F(CollectionTest, SortOrderAscending)
{
    // Checks that the collection is empty
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    // Adds 1, 2, 3 to the collection. They are out of order
    collection->push_back(3);
    collection->push_back(1);
    collection->push_back(2);
    ASSERT_EQ(collection->size(), 3);

    // Sort the collection
    std::sort(collection->begin(), collection->end());

    // Checks entire range with the value expected at the position
    ASSERT_TRUE(std::is_sorted(collection->begin(), collection->end()));
    EXPECT_EQ(collection->front(), 1);
    EXPECT_EQ(collection->at(1), 2);
    EXPECT_EQ(collection->back(), 3);
    EXPECT_EQ(collection->size(), 3);
}

// Negative Test- Checks that reserving past the max size throws a length error
TEST_F(CollectionTest, ReservePastMaxLengthError)
{
    // Checks that the collection is empty
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0);

    // Adds 10 entries
    add_entries(10);
    ASSERT_EQ(collection->size(), 10);

    // Checks that reserving past the max size throws correctly
    ASSERT_THROW(collection->reserve(collection->max_size() + 1), std::length_error);

    // Checks that the collection remains even after the failed call
    EXPECT_EQ(collection->size(), 10);

}