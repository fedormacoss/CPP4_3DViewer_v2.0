#include "obj_parser.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>
#include "../model/model.h"

namespace s21
{
    // Основной метод парсинга OBJ-файла
    bool ObjParser::Parse(const std::string &path, Model *model)
    {
        std::ifstream file(path);
        if (!file.is_open())
            return false; // Проверка открытия файла

        std::string line;
        while (std::getline(file, line))
        { // Построчное чтение
            std::istringstream iss(line);
            std::string type;
            iss >> type;

            if (type == "v")
            { // Обработка вершин
                float x, y, z;
                if (iss >> x >> y >> z)
                {
                    model->initial_vertices_.push_back(x);
                    model->initial_vertices_.push_back(y);
                    model->initial_vertices_.push_back(z);
                }
            }
            else if (type == "f")
            { // Обработка полигонов
                ProcessFace(iss, model);
            }
        }
        return true;
    }

    // Обработка строки с полигоном (f v1/vt1/vn1 v2/vt2/vn2 ...)
void ObjParser::ProcessFace(std::istringstream &iss, Model *model)
{
    std::vector<unsigned int> face; // Временное хранилище индексов
    std::string token;
    while (iss >> token)
    {
        size_t pos = token.find('/');
        if (pos != std::string::npos)
        {
            token = token.substr(0, pos);
        }
        try
        {
            int index = std::stoi(token);
            if (index != 0)
            {
                if (index < 0)
                {
                    size_t vertex_count = model->initial_vertices().size() / 3;
                    index = vertex_count + index + 1;
                }
                face.push_back(abs(index) - 1); // Сохраняем во временный вектор
            }
        }
        catch (...)
        {
            continue;
        }
    }

    // Формирование линий из полигона (каждая грань -> набор ребер)
    for (size_t i = 0; i < face.size(); ++i)
    {
        model->add_index(face[i]);
        model->add_index(face[(i + 1) % face.size()]); // Замыкание контура
    }
}

} // namespace s21