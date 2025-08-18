#include <gtest/gtest.h>
#include "utility/obj_parser.h"
#include "model/model.h"
#include <sstream>
#include <fstream>
#include <cstdio> // для remove()

namespace s21 {

class ObjParserTest : public ::testing::Test {
    
protected:
    Model model;
};

TEST_F(ObjParserTest, ParseValidFile) {
    EXPECT_TRUE(ObjParser::Parse("tests/cube.obj", &model));
    EXPECT_EQ(model.vertex_count(), 8);
    EXPECT_EQ(model.edge_count(), 36);
}

TEST_F(ObjParserTest, ParseInvalidFile) {
    EXPECT_FALSE(ObjParser::Parse("invalid_file.obj", &model));
}

TEST_F(ObjParserTest, ParseVertex) {
    // Создаем временный файл с одной вершиной
    const char* filename = "tests/single_vertex.obj";
    {
        std::ofstream file(filename);
        file << "v 1.0 2.0 3.0\n";
    }
    
    EXPECT_TRUE(ObjParser::Parse(filename, &model));
    const auto& vertices = model.vertices();
    ASSERT_EQ(vertices.size(), 3);
    EXPECT_FLOAT_EQ(vertices[0], 1.0f);
    EXPECT_FLOAT_EQ(vertices[1], 2.0f);
    EXPECT_FLOAT_EQ(vertices[2], 3.0f);
    
    // Удаляем временный файл
    remove(filename);
}

TEST_F(ObjParserTest, ParseFace) {
    // Создаем временный файл с гранью
    const char* filename = "tests/single_face.obj";
    {
        std::ofstream file(filename);
        file << "v 0.0 0.0 0.0\n";
        file << "v 1.0 0.0 0.0\n";
        file << "v 0.0 1.0 0.0\n";
        file << "f 1 2 3\n";
    }
    
    EXPECT_TRUE(ObjParser::Parse(filename, &model));
    const auto& indices = model.indices();
    // Ожидаем 6 индексов (3 ребра: 1-2, 2-3, 3-1)
    ASSERT_EQ(indices.size(), 6);
    EXPECT_EQ(indices[0], 0);
    EXPECT_EQ(indices[1], 1);
    EXPECT_EQ(indices[2], 1);
    EXPECT_EQ(indices[3], 2);
    EXPECT_EQ(indices[4], 2);
    EXPECT_EQ(indices[5], 0);
    
    remove(filename);
}

TEST_F(ObjParserTest, ParseFaceWithNegativeIndices) {
    // Создаем временный файл с отрицательными индексами
    const char* filename = "tests/negative_face.obj";
    {
        std::ofstream file(filename);
        file << "v 0.0 0.0 0.0\n"; // v1
        file << "v 1.0 0.0 0.0\n"; // v2
        file << "v 0.0 1.0 0.0\n"; // v3
        file << "f -3 -2 -1\n";    // Должно соответствовать v1, v2, v3
    }
    
    EXPECT_TRUE(ObjParser::Parse(filename, &model));
    const auto& indices = model.indices();
    ASSERT_EQ(indices.size(), 6);
    EXPECT_EQ(indices[0], 0); // -3 -> v1 (индекс 0)
    EXPECT_EQ(indices[1], 1); // -2 -> v2 (индекс 1)
    EXPECT_EQ(indices[2], 1); // -2 -> v2 (индекс 1)
    EXPECT_EQ(indices[3], 2); // -1 -> v3 (индекс 2)
    
    remove(filename);
}

TEST_F(ObjParserTest, ParseFaceWithTextureNormals) {
    // Создаем временный файл с текстурными координатами и нормалями
    const char* filename = "tests/texture_normals.obj";
    {
        std::ofstream file(filename);
        file << "v 0.0 0.0 0.0\n";
        file << "v 1.0 0.0 0.0\n";
        file << "v 0.0 1.0 0.0\n";
        file << "f 1/2/3 4/5/6 7/8/9\n";
    }
    
    EXPECT_TRUE(ObjParser::Parse(filename, &model));
    const auto& indices = model.indices();
    // Ожидаем 6 индексов (3 ребра)
    ASSERT_EQ(indices.size(), 6);
    EXPECT_EQ(indices[0], 0); // Первая вершина
    EXPECT_EQ(indices[1], 1); // Вторая вершина
    
    remove(filename);
}

}  // namespace s21