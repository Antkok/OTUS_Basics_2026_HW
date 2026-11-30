#include <vector>
#include <gtest/gtest.h>


// Создание контейнера
TEST(Vector, CreateEmptyVector) {
    std::vector<int> vec;

    EXPECT_TRUE(vec.empty());
    EXPECT_EQ(vec.size(), 0u);
    EXPECT_EQ(vec.capacity(), 0u);
}

TEST(Vector, CreateZeroInitElements) {
    std::vector<int> vec(5);

    EXPECT_EQ(vec.size(), 5u);
    for (int v : vec) {
        EXPECT_EQ(v, 0);
    }
}

TEST(Vector, CreateNoZeroInitElements1) {
    std::vector<int> vec(3, 7);

    EXPECT_EQ(vec.size(), 3u);
    for (int v : vec) {
        EXPECT_EQ(v, 7);
    }
}

TEST(Vector, CreateNoZeroInitElements2) {
    std::vector<int> vec{1, 2, 3};

    EXPECT_EQ(vec.size(), 3u);
    EXPECT_EQ(vec[0], 1);
    EXPECT_EQ(vec[1], 2);
    EXPECT_EQ(vec[2], 3);
}

TEST(Vector, UseCopyConstructor) {
    std::vector<int> original{1, 2, 3};

    std::vector<int> copy(original);
    copy.push_back(4);

    EXPECT_EQ(original.size(), 3u);
    EXPECT_EQ(copy.size(), 4u);
}


// Вставка элементов в конец
TEST(Vector, PushBack1) {
    std::vector<int> vec{1, 2};

    vec.push_back(3);

    EXPECT_EQ(vec.size(), 3u);
    EXPECT_EQ(vec.back(), 3);
    EXPECT_EQ(vec[2], 3);
}

TEST(Vector, PushBack2) {
    std::vector<int> vec;
    for (int i = 1; i <= 5; ++i) {
        vec.push_back(i);
    }

    EXPECT_EQ(vec.size(), 5u);
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(vec[i], i + 1);
    }
}

TEST(Vector, CheckCapacity) {
    std::vector<int> vec;

    vec.push_back(1);
    size_t capAfterFirst = vec.capacity();
    vec.push_back(2);
    vec.push_back(3);
    vec.push_back(4);
    vec.push_back(5);

    EXPECT_EQ(vec.size(), 5u);
    EXPECT_GE(vec.capacity(), vec.size());
    EXPECT_GE(vec.capacity(), capAfterFirst);
}


// Вставка элементов в начало
TEST(Vector, InsertFront1) {
    std::vector<int> vec{2, 3};

    vec.insert(vec.begin(), 1);

    EXPECT_EQ(vec.size(), 3u);
    EXPECT_EQ(vec.front(), 1);
    EXPECT_EQ(vec[0], 1);
    EXPECT_EQ(vec[1], 2);
    EXPECT_EQ(vec[2], 3);
}

TEST(Vector, InsertFront2) {
    std::vector<int> vec;

    vec.insert(vec.begin(), 3);
    vec.insert(vec.begin(), 2);
    vec.insert(vec.begin(), 1);

    std::vector<int> expected{1, 2, 3};
    EXPECT_EQ(vec, expected);
}


// Вставка элементов в середину
TEST(Vector, InsertInMiddle) {
    std::vector<int> vec{10, 20, 40, 50};

    vec.insert(vec.begin() + 2, 30);

    std::vector<int> expected{10, 20, 30, 40, 50};
    EXPECT_EQ(vec, expected);
}


// Удаление элементов из конца
TEST(Vector, PopBack1) {
    std::vector<int> vec{1, 2, 3};

    vec.pop_back();

    EXPECT_EQ(vec.size(), 2u);
    EXPECT_EQ(vec.back(), 2);
}

TEST(Vector, PopBack2) {
    std::vector<int> vec{1, 2, 3};

    vec.pop_back();
    vec.pop_back();
    vec.pop_back();

    EXPECT_TRUE(vec.empty());
    EXPECT_EQ(vec.size(), 0u);
}


// Удаление элементов из начала
TEST(Vector, EraseBegin1) {
    std::vector<int> vec{1, 2, 3};

    vec.erase(vec.begin());

    std::vector<int> expected{2, 3};
    EXPECT_EQ(vec, expected);
}

TEST(Vector, EraseBegin2) {
    std::vector<int> vec{777};

    vec.erase(vec.begin());

    EXPECT_TRUE(vec.empty());
}


// Удаление элементов из середины
TEST(Vector, EraseMiddle1) {
    std::vector<int> vec{10, 20, 30, 40, 50};

    vec.erase(vec.begin() + 2);

    std::vector<int> expected{10, 20, 40, 50};
    EXPECT_EQ(vec, expected);
}

TEST(Vector, EraseMiddle2) {
    std::vector<int> vec{1, 2, 3, 4, 5};

    vec.erase(vec.begin() + 1, vec.begin() + 3);

    std::vector<int> expected{1, 4, 5};
    EXPECT_EQ(vec, expected);
}


//  Получение элементов из контейнера
TEST(Vector, GetElements1) {
    std::vector<int> vec{10, 20, 30};

    EXPECT_EQ(vec[0], 10);
    EXPECT_EQ(vec[1], 20);
    EXPECT_EQ(vec[2], 30);
}

TEST(Vector, GetElements2) {
    std::vector<int> vec{10, 20, 30};

    EXPECT_EQ(vec.at(0), 10);
    EXPECT_EQ(vec.at(2), 30);
}

TEST(Vector, GetElements3) {
    std::vector<int> vec{10, 20, 30};

    EXPECT_THROW(vec.at(5), std::out_of_range);
    EXPECT_THROW(vec.at(vec.size()), std::out_of_range);
}

TEST(Vector, GetElements4) {
    std::vector<int> vec{10, 20, 30};

    EXPECT_EQ(vec.front(), 10);
    EXPECT_EQ(vec.back(), 30);
}

TEST(Vector, GetElements5) {
    std::vector<int> vec{1, 2, 3};

    int* ptr = vec.data();

    ASSERT_NE(ptr, nullptr);
    EXPECT_EQ(ptr[0], 1);
    EXPECT_EQ(ptr[1], 2);
    EXPECT_EQ(ptr[2], 3);
}


//  Получение размера контейнера
TEST(Vector, GetSizeForEmptyVector) {
    std::vector<int> vec;
    EXPECT_EQ(vec.size(), 0u);
    EXPECT_TRUE(vec.empty());
}

TEST(Vector, GetSizeVectorSize1) {
    std::vector<int> vec;
    EXPECT_EQ(vec.size(), 0u);

    vec.push_back(1);
    EXPECT_EQ(vec.size(), 1u);

    vec.insert(vec.begin(), 0);
    EXPECT_EQ(vec.size(), 2u);

    vec.insert(vec.begin() + 1, 5);
    EXPECT_EQ(vec.size(), 3u);
}

TEST(Vector, GetSizeVectorSize2) {
    std::vector<int> vec{1, 2, 3, 4};

    vec.pop_back();
    EXPECT_EQ(vec.size(), 3u);

    vec.erase(vec.begin());
    EXPECT_EQ(vec.size(), 2u);

    vec.erase(vec.begin());
    EXPECT_EQ(vec.size(), 1u);
}

TEST(Vector, GetSizeVectorSize3) {
    std::vector<int> vec{1, 2, 3};

    vec.clear();

    EXPECT_TRUE(vec.empty());
    EXPECT_EQ(vec.size(), 0u);
}