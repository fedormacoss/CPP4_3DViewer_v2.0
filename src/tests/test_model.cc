#include <gtest/gtest.h>
#include "model/model.h"
#include <cmath>
#include <vector>

namespace s21 {

constexpr float kEpsilon = 1e-6;

class ModelTest : public ::testing::Test {
    
protected:
    Model model;
    
    void SetUp() override {
        // Создаем простую модель: треугольник
        // Вместо прямого доступа к приватным полям используем публичные методы
        EXPECT_TRUE(model.LoadModel("tests/model1.obj"));
    }
};

TEST_F(ModelTest, LoadModelSuccess) {
    EXPECT_GT(model.vertex_count(), 0);
    EXPECT_GT(model.edge_count(), 0);
}

TEST_F(ModelTest, LoadModelFailure) {
    EXPECT_FALSE(model.LoadModel("non_existent.obj"));
}

TEST_F(ModelTest, Translation) {
    // Сохраняем исходное состояние
    std::vector<float> original = model.vertices();
    
    // Применяем трансформацию
    model.SetTranslation(2.0f, 3.0f, 4.0f);
    
    // Проверяем результат
    const auto& verts = model.vertices();
    EXPECT_NEAR(verts[0], original[0] + 2.0f, kEpsilon);
    EXPECT_NEAR(verts[1], original[1] + 3.0f, kEpsilon);
    EXPECT_NEAR(verts[2], original[2] + 4.0f, kEpsilon);
}

TEST_F(ModelTest, RotationX) {
    // Применяем вращение
    model.SetRotation(90.0f, 0.0f, 0.0f);
    
    // Проверяем результат для конкретной вершины
    const auto& verts = model.vertices();
    EXPECT_NEAR(verts[6], 0.0f, kEpsilon);
    EXPECT_NEAR(verts[7], 0.0f, kEpsilon);
    EXPECT_NEAR(verts[8], 1.0f, kEpsilon);
}

TEST_F(ModelTest, RotationY) {
    // Применяем вращение
    model.SetRotation(0.0f, 90.0f, 0.0f);
    
    // Проверяем результат для конкретной вершины
    const auto& verts = model.vertices();
    EXPECT_NEAR(verts[3], 0.0f, kEpsilon);
    EXPECT_NEAR(verts[4], 0.0f, kEpsilon);
    EXPECT_NEAR(verts[5], -1.0f, kEpsilon);
}

TEST_F(ModelTest, Scale) {
    // Сохраняем исходное состояние
    std::vector<float> original = model.vertices();
    
    // Применяем масштабирование
    model.SetScale(2.5f);
    
    // Проверяем результат
    const auto& verts = model.vertices();
    EXPECT_NEAR(verts[3], original[3] * 2.5f, kEpsilon);
}

TEST_F(ModelTest, ResetTransformations) {
    // Применяем трансформации
    model.SetTranslation(1.0f, 2.0f, 3.0f);
    model.SetRotation(45.0f, 45.0f, 45.0f);
    model.SetScale(0.5f);
    
    // Сбрасываем трансформации
    model.ResetTransformations();
    
    // Создаем эталонную модель
    Model reference;
    EXPECT_TRUE(reference.LoadModel("tests/model1.obj"));
    
    // Сравниваем вершины
    const auto& verts = model.vertices();
    const auto& ref_verts = reference.vertices();
    
    for (size_t i = 0; i < verts.size(); ++i) {
        EXPECT_NEAR(verts[i], ref_verts[i], kEpsilon);
    }
}

TEST_F(ModelTest, VertexCount) {
    EXPECT_EQ(model.vertex_count(), 8);
}

TEST_F(ModelTest, EdgeCount) {
    EXPECT_EQ(model.edge_count(), 36);
}

}  // namespace s21
