#include <string>
#include <vector>
#include <filesystem>
#include <stdexcept>
#include <OpenXLSX.hpp>
#include "se/document.hpp"
#include "se/xlsx_reader.hpp"
namespace se {
    std::vector<Document> XlsxReader::read(const std::filesystem::path& path) const {
        std::vector<Document> result;
        if (!std::filesystem::exists(path)) {
            throw std::invalid_argument("Файл не существует " + path.string());
        }
        OpenXLSX::XLDocument file;
        try {
            file.open(path.string());
        } catch (const std::exception& e) {
            throw std::runtime_error("Не получается парсить файл " + path.string());
        }
        OpenXLSX::XLWorkbook wb = file.workbook();
        OpenXLSX::XLWorksheet wk = wb.worksheet(1); 
        int title_id = -1;
        int content_id = -1;
        auto first_row = wk.row(1);
        for (const auto& c : first_row.cells()) {
            if (c.value().type() == OpenXLSX::XLValueType::String) {
                std::string c_name = c.getString();
                if (c_name == "title") {
                    title_id = c.cellReference().column();
                } else if (c_name == "content") {
                    content_id = c.cellReference().column();
                }
            }
        }
        if (title_id == -1 || content_id == -1) {
            throw std::invalid_argument("Нет заголовка или контента в файле " + path.string());
        }
        for (std::size_t i = 2; i <= wk.rowCount(); ++i) {
            auto titlee = wk.cell(i, title_id);
            auto contente = wk.cell(i, content_id);
            auto t_type = titlee.value().type();
            auto c_type = contente.value().type();
            if (t_type == OpenXLSX::XLValueType::Empty && c_type == OpenXLSX::XLValueType::Empty) {
                continue;
            } 
            std::string title;
            if (t_type == OpenXLSX::XLValueType::String) {
                title = titlee.getString();
            } else if (t_type != OpenXLSX::XLValueType::Empty) {
                throw std::invalid_argument(path.string() + " - этот файл содержит строку таблицы, которая не является текстовой, под номером " + std::to_string(i));
            }
            std::string content;
            if (c_type == OpenXLSX::XLValueType::String) {
                content = contente.getString();
            } else if (c_type != OpenXLSX::XLValueType::Empty) {
                throw std::invalid_argument(path.string() + " - этот файл содержит строку таблицы, которая не является текстовой, под номером " + std::to_string(i));
            }
            result.push_back(Document{path, std::move(title), std::move(content)});
        }
        file.close();
        return result;
    }
}