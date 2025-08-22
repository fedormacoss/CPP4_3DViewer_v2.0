#include <gtest/gtest.h>
#include "utility/obj_parser.h"
#include "model/model.h"
#include <sstream>
#include <fstream>
#include <cstdio> // для remove()

namespace s21 {

class ObjParserTest : public ::testing::Test {
protected:
    void SetUp() override {
        model = new Model();
        parser = new ObjParser();
    }

    void TearDown() override {
        delete model;
        delete parser;
    }

    Model* model;
    ObjParser* parser;
};

TEST_F(ObjParserTest, ProcessFace_Triangle) {
    std::istringstream iss("f 1 2 3");
    parser->ProcessFace(iss, model);

    std::vector<unsigned int> expected = { 0, 1, 1, 2, 2, 0};
    EXPECT_EQ(model->indices(), expected);
}

TEST_F(ObjParserTest, ProcessFace_Quad) {
    std::istringstream iss("f 1 2 3 4");
    parser->ProcessFace(iss, model);

    std::vector<unsigned int> expected = {0, 1, 1, 2, 2, 3, 3, 0};
    EXPECT_EQ(model->indices(), expected);
}

TEST_F(ObjParserTest, ProcessFace_WithNegativeIndices) {
    model->set_initial_vertices(std::vector<float>(12, 1.0f));

    std::istringstream iss("f -1 -2 -3");
    parser->ProcessFace(iss, model);

    std::vector<unsigned int> expected = {3, 2, 2, 1, 1, 3};
    EXPECT_EQ(model->indices(), expected);
}

TEST_F(ObjParserTest, ProcessFace_SkipsInvalidTokens) {
    std::istringstream iss("f 1 abc 3");
    parser->ProcessFace(iss, model);

    std::vector<unsigned int> expected = {0, 2, 2, 0}; 
    EXPECT_EQ(model->indices(), expected);
}

TEST_F(ObjParserTest, ProcessFace_EmptyFace) {
    std::istringstream iss("f");
    parser->ProcessFace(iss, model);

    EXPECT_TRUE(model->indices().empty());
}

}  // namespace s21