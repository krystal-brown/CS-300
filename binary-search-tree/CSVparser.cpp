#include "CSVparser.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

namespace csv {

    // ---------------- Row ----------------

    Row::Row(const std::vector<std::string>& header)
        : _header(header) {
    }

    Row::~Row() {}

    unsigned int Row::size(void) const {
        return (unsigned int)_values.size();
    }

    void Row::push(const std::string& val) {
        _values.push_back(val);
    }

    bool Row::set(const std::string& key, const std::string& value) {
        for (unsigned int i = 0; i < _header.size(); ++i) {
            if (_header[i] == key) {
                if (i < _values.size()) {
                    _values[i] = value;
                    return true;
                }
            }
        }
        return false;
    }

    const std::string Row::operator[](unsigned int pos) const {
        if (pos < _values.size()) return _values[pos];
        throw Error("index out of range");
    }

    const std::string Row::operator[](const std::string& valueName) const {
        for (unsigned int i = 0; i < _header.size(); ++i) {
            if (_header[i] == valueName) {
                if (i < _values.size()) return _values[i];
                break;
            }
        }
        throw Error("unknown column");
    }

    std::ostream& operator<<(std::ostream& os, const Row& row) {
        for (unsigned int i = 0; i < row._values.size(); ++i) {
            if (i) os << ",";
            os << row._values[i];
        }
        return os;
    }

    std::ofstream& operator<<(std::ofstream& os, const Row& row) {
        for (unsigned int i = 0; i < row._values.size(); ++i) {
            if (i) os << ",";
            os << row._values[i];
        }
        return os;
    }

    // ---------------- Parser ----------------

    Parser::Parser(const std::string& file, const DataType& type, char sep)
        : _file(file), _type(type), _sep(sep) {

        std::ifstream infile(_file);
        if (!infile) {
            throw Error("cannot open file");
        }

        std::string line;
        bool first = true;

        while (std::getline(infile, line)) {
            _originalFile.push_back(line);

            if (first) {
                parseHeader();
                first = false;
            }
            else {
                parseContent();
            }
        }
    }

    Parser::~Parser(void) {
        for (Row* r : _content) {
            delete r;
        }
    }

    void Parser::parseHeader(void) {
        if (_originalFile.empty()) return;

        std::stringstream ss(_originalFile[0]);
        std::string item;

        while (std::getline(ss, item, _sep)) {
            _header.push_back(item);
        }
    }

    void Parser::parseContent(void) {
        if (_originalFile.size() <= _content.size() + 1) return;

        std::string line = _originalFile[_content.size() + 1];
        std::stringstream ss(line);
        std::string item;

        Row* row = new Row(_header);

        while (std::getline(ss, item, _sep)) {
            row->push(item);
        }

        _content.push_back(row);
    }

    Row& Parser::getRow(unsigned int row) const {
        if (row < _content.size()) return *_content[row];
        throw Error("row index out of range");
    }

    unsigned int Parser::rowCount(void) const {
        return (unsigned int)_content.size();
    }

    unsigned int Parser::columnCount(void) const {
        return (unsigned int)_header.size();
    }

    std::vector<std::string> Parser::getHeader(void) const {
        return _header;
    }

    const std::string Parser::getHeaderElement(unsigned int pos) const {
        if (pos < _header.size()) return _header[pos];
        throw Error("header element out of range");
    }

    const std::string& Parser::getFileName(void) const {
        return _file;
    }

    bool Parser::deleteRow(unsigned int row) {
        if (row < _content.size()) {
            delete _content[row];
            _content.erase(_content.begin() + row);
            return true;
        }
        return false;
    }

    bool Parser::addRow(unsigned int pos, const std::vector<std::string>& row) {
        if (pos <= _content.size()) {
            Row* r = new Row(_header);
            for (auto& v : row) r->push(v);
            _content.insert(_content.begin() + pos, r);
            return true;
        }
        return false;
    }

    void Parser::sync(void) const {
        // no-op for this project
    }

    Row& Parser::operator[](unsigned int row) const {
        return getRow(row);
    }

}
