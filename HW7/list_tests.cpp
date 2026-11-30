#include <list>
#include <gtest/gtest.h>


// Создание контейнера
TEST(ListCreation, EmptyList) {
    std::list<int> list;

    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0u);
}

TEST(ListCreation, NoZeroInitElements) {
    std::list<int> list{1, 2, 3};

    EXPECT_EQ(list.size(), 3u);
    EXPECT_EQ(list.front(), 1);
    EXPECT_EQ(list.back(), 3);
}

TEST(ListCreation, UseCopyConstructor) {
    std::list<int> original{1, 2, 3};

    std::list<int> copy(original);
    copy.push_back(4);

    EXPECT_EQ(original.size(), 3u);
    EXPECT_EQ(copy.size(), 4u);
}


// Вставка элементов в конец
TEST(ListInsertBack, PushBack1) {
    std::list<int> list{1, 2};

    list.push_back(3);

    EXPECT_EQ(list.size(), 3u);
    EXPECT_EQ(list.back(), 3);
}

TEST(ListInsertBack, PushBack2) {
    std::list<int> list;
    for (int i = 1; i <= 5; ++i) {
        list.push_back(i);
    }

    EXPECT_EQ(list.size(), 5u);
    EXPECT_EQ(list.front(), 1);
    EXPECT_EQ(list.back(), 5);
}


// Вставка элементов в начало
TEST(ListInsertFront, PushFront1) {
    std::list<int> list{2, 3};

    list.push_front(1);

    EXPECT_EQ(list.size(), 3u);
    EXPECT_EQ(list.front(), 1);
}

TEST(ListInsertFront, PushFront2) {
    std::list<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    EXPECT_EQ(list.size(), 3u);
    EXPECT_EQ(list.front(), 3);
    EXPECT_EQ(list.back(), 1);
}


// Вставка элементов в середину
TEST(ListInsertMiddle, InsertInMiddle1) {
    std::list<int> list{1, 3};

    auto it = list.begin();
    ++it;
    list.insert(it, 2);

    EXPECT_EQ(list.size(), 3u);
    EXPECT_EQ(list.front(), 1);
    EXPECT_EQ(list.back(), 3);
}

TEST(ListInsertMiddle, InsertInMiddle2) {
    std::list<int> list{10, 20, 40, 50};

    auto it = list.begin();
    std::advance(it, 2);
    list.insert(it, 30);

    std::list<int> expected{10, 20, 30, 40, 50};
    EXPECT_EQ(list, expected);
}


// Удаление элементов из конца
TEST(ListRemoveBack, PopBack1) {
    std::list<int> list{1, 2, 3};

    list.pop_back();

    EXPECT_EQ(list.size(), 2u);
    EXPECT_EQ(list.back(), 2);
}

// Удаление элементов из начала
TEST(ListRemoveFront, PopFront) {
    std::list<int> list{1, 2, 3};

    list.pop_front();

    EXPECT_EQ(list.size(), 2u);
    EXPECT_EQ(list.front(), 2);
}


// Удаление элементов из середины
TEST(ListRemoveMiddle, EraseMiddle1) {
    std::list<int> list{10, 20, 30, 40, 50};

    auto it = list.begin();
    std::advance(it, 2);
    list.erase(it);

    std::list<int> expected{10, 20, 40, 50};
    EXPECT_EQ(list, expected);
}

TEST(ListRemoveMiddle, EraseMiddle2) {
    std::list<int> list{1, 2, 3, 4, 5};

    auto tmp1 = list.begin();
    std::advance(tmp1, 1);
    auto tmp2 = tmp1;
    std::advance(tmp2, 2);
    list.erase(tmp1, tmp2);

    std::list<int> expected{1, 4, 5};
    EXPECT_EQ(list, expected);
}


//  Получение элементов из контейнера
TEST(ListAccess, GetElements1) {
    std::list<int> list{10, 20, 30};

    EXPECT_EQ(list.front(), 10);
    EXPECT_EQ(list.back(), 30);
}

TEST(ListAccess, GetElements2) {

    std::list<int> list{777};
    EXPECT_EQ(list.front(), 777);
    EXPECT_EQ(list.back(), 777);
}

TEST(ListAccess, GetElements3) {
    std::list<int> list{1, 2, 3, 4, 5};

    std::list<int> collected;
    for (int value : list) {
        collected.push_back(value);
    }

    EXPECT_EQ(collected, list);
}


//  Получение размера контейнера
TEST(ListSize, EmptyList) {
    std::list<int> list;
    EXPECT_EQ(list.size(), 0u);
}

TEST(ListSize, ListSize1) {
    std::list<int> list;
    EXPECT_EQ(list.size(), 0u);

    list.push_back(1);
    EXPECT_EQ(list.size(), 1u);

    list.push_front(0);
    EXPECT_EQ(list.size(), 2u);

    auto it = list.begin();
    ++it;
    list.insert(it, 5);
    EXPECT_EQ(list.size(), 3u);
}

TEST(ListSize, ListSize2) {
    std::list<int> list{1, 2, 3, 4};

    list.pop_back();
    EXPECT_EQ(list.size(), 3u);

    list.pop_front();
    EXPECT_EQ(list.size(), 2u);

    auto it = list.begin();
    list.erase(it);
    EXPECT_EQ(list.size(), 1u);
}