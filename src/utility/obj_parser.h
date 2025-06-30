#pragma once
#include <string>
#include <vector>
#include <sstream>

namespace s21 {
class Model;  // Предварительное объявление

class ObjParser {
public:
    // Парсинг OBJ-файла
    static bool Parse(const std::string& path, Model* model);
    
private:
    // Обработка данных о полигонах (строка с 'f')
    static void ProcessFace(std::istringstream& iss, Model* model);
};

}  // namespace s21