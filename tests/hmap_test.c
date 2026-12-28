#include <stdio.h>
#include <stc/cstr.h>
#include "ctest.h"

#define T Intmap, int, int
#include <stc/hashmap.h>

TEST(hashmap, mapdemo1)
{
    Intmap nums = {0};
    Intmap_insert(&nums, 8, 64);
    Intmap_insert(&nums, 11, 121);
    EXPECT_EQ(64, *Intmap_at(&nums, 8));
    Intmap_drop(&nums);
}

#define T SImap, cstr, int, (c_pro_key)
#include <stc/hashmap.h>

TEST(hashmap, mapdemo2)
{
    SImap nums = {0};
    SImap_clear(&nums);
    SImap_put(&nums, "Hello", 64);
    SImap_put(&nums, "Groovy", 121);
    SImap_put(&nums, "Groovy", 200); // overwrite previous

    EXPECT_EQ(200, *SImap_at(&nums, "Groovy"));
    EXPECT_EQ(64, *SImap_at(&nums, "Hello"));

    SImap_drop(&nums);
}


#define T Strmap, cstr, cstr, (c_pro_key | c_pro_val)
#include <stc/hashmap.h>

TEST(hashmap, mapdemo3)
{
    Strmap map = {0};
    Strmap_emplace(&map, "Map", "test");
    Strmap_emplace(&map, "Make", "my");
    Strmap_emplace(&map, "Hello", "world");
    Strmap_emplace(&map, "Sunny", "day");

    Strmap_iter it = Strmap_find(&map, "Make");
    Strmap_erase_at(&map, it);
    Strmap_erase(&map, "Hello");

    Strmap res1 = c_make(Strmap, {{"Map", ""}, {"Sunny", ""}});
    Strmap res2 = c_make(Strmap, {{"Sunny", ""}, {"Map", ""}});

    EXPECT_TRUE(Strmap_eq(&res1, &map));
    EXPECT_TRUE(Strmap_eq(&res2, &map));

    c_drop(Strmap, &map, &res1, &res2);
}

#define T DefaultBodyMap, int, int
#define i_header
#include <stc/hashmap.h>

#define T DefaultBodyMap, int, int
#define i_body
#include <stc/hashmap.h>

#define T CustomBodyMap, int, int
#define i_header
#define i_max_load_factor 0.5f
#include <stc/hashmap.h>

#define T CustomBodyMap, int, int
#define i_body
#define i_max_load_factor 0.5f
#include <stc/hashmap.h>

TEST(hashmap, body_load_factor)
{
    DefaultBodyMap def = {0};
    CustomBodyMap custom = {0};
    EXPECT_TRUE(DefaultBodyMap_reserve(&def, 16));
    EXPECT_TRUE(CustomBodyMap_reserve(&custom, 16));
    EXPECT_FLOAT_EQ(0.80f, DefaultBodyMap_max_load_factor(&def));
    EXPECT_FLOAT_EQ(0.5f, CustomBodyMap_max_load_factor(&custom));
    EXPECT_EQ((isize_t)((float)def.bucket_count * 0.80f), DefaultBodyMap_capacity(&def));
    EXPECT_EQ((isize_t)((float)custom.bucket_count * 0.5f), CustomBodyMap_capacity(&custom));
    EXPECT_TRUE(DefaultBodyMap_insert(&def, 1, 2).inserted);
    EXPECT_TRUE(CustomBodyMap_insert(&custom, 1, 2).inserted);
    EXPECT_EQ(2, *DefaultBodyMap_at(&def, 1));
    EXPECT_EQ(2, *CustomBodyMap_at(&custom, 1));
    DefaultBodyMap_drop(&def);
    CustomBodyMap_drop(&custom);
}
