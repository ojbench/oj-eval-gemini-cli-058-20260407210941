#ifndef SRC_HPP
#define SRC_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <sstream>
#include <cstring>

class BasicException {
protected:
    std::string msg;
    const char *message;

public:
    explicit BasicException(const char *_message) : msg(_message) {
        message = msg.c_str();
    }
    BasicException(const BasicException& other) : msg(other.msg) {
        message = msg.c_str();
    }
    BasicException& operator=(const BasicException& other) {
        if (this != &other) {
            msg = other.msg;
            message = msg.c_str();
        }
        return *this;
    }

    virtual const char *what() const {
        return message;
    }
};

class ArgumentException: public BasicException {
public:
    explicit ArgumentException(const char *_message) : BasicException(_message) {}
};

class IteratorException: public BasicException {
public:
    explicit IteratorException(const char *_message) : BasicException(_message) {}
};

struct Pokemon {
    char name[12];
    int id;
    char types[80];
};

class Pokedex {
private:
    std::map<int, Pokemon> pokedex;
    std::string filename;

    const std::vector<std::string> VALID_TYPES = {
        "normal", "fire", "water", "grass", "electric", "flying", "ground"
    };

    float get_multiplier(const std::string& atk, const std::string& def) const {
        if (atk == "normal") {
            return 1.0f;
        } else if (atk == "fire") {
            if (def == "fire" || def == "water") return 0.5f;
            if (def == "grass") return 2.0f;
            return 1.0f;
        } else if (atk == "water") {
            if (def == "water" || def == "grass") return 0.5f;
            if (def == "fire" || def == "ground") return 2.0f;
            return 1.0f;
        } else if (atk == "grass") {
            if (def == "fire" || def == "grass" || def == "flying") return 0.5f;
            if (def == "water" || def == "ground") return 2.0f;
            return 1.0f;
        } else if (atk == "electric") {
            if (def == "electric" || def == "grass") return 0.5f;
            if (def == "water" || def == "flying") return 2.0f;
            if (def == "ground") return 0.0f;
            return 1.0f;
        } else if (atk == "flying") {
            if (def == "electric") return 0.5f;
            if (def == "grass") return 2.0f;
            return 1.0f;
        } else if (atk == "ground") {
            if (def == "grass") return 0.5f;
            if (def == "fire" || def == "electric") return 2.0f;
            if (def == "flying") return 0.0f;
            return 1.0f;
        }
        return 1.0f;
    }

public:
    explicit Pokedex(const char *_fileName) : filename(_fileName) {
        std::ifstream ifs(filename);
        if (ifs.is_open()) {
            int size;
            if (ifs >> size) {
                for (int i = 0; i < size; ++i) {
                    Pokemon p;
                    ifs >> p.id >> p.name >> p.types;
                    pokedex[p.id] = p;
                }
            }
            ifs.close();
        }
    }

    ~Pokedex() {
        std::ofstream ofs(filename);
        if (ofs.is_open()) {
            ofs << pokedex.size() << "\n";
            for (const auto& pair : pokedex) {
                ofs << pair.second.id << " " << pair.second.name << " " << pair.second.types << "\n";
            }
            ofs.close();
        }
    }

    bool pokeAdd(const char *name, int id, const char *types) {
        std::string s_name(name);
        if (s_name.empty()) {
            std::string err = "Argument Error: PM Name Invalid ()";
            throw ArgumentException(err.c_str());
        }
        for (char c : s_name) {
            if (!isalpha(c)) {
                std::string err = "Argument Error: PM Name Invalid (" + s_name + ")";
                throw ArgumentException(err.c_str());
            }
        }
        
        if (id <= 0) {
            std::string err = "Argument Error: PM ID Invalid (" + std::to_string(id) + ")";
            throw ArgumentException(err.c_str());
        }
        
        std::string s_types(types);
        if (s_types.empty()) {
            std::string err = "Argument Error: PM Type Invalid ()";
            throw ArgumentException(err.c_str());
        }
        std::vector<std::string> type_list;
        std::stringstream ss(s_types);
        std::string item;
        while (std::getline(ss, item, '#')) {
            if (std::find(VALID_TYPES.begin(), VALID_TYPES.end(), item) == VALID_TYPES.end()) {
                std::string err = "Argument Error: PM Type Invalid (" + item + ")";
                throw ArgumentException(err.c_str());
            }
            type_list.push_back(item);
        }
        
        if (pokedex.find(id) != pokedex.end()) {
            return false;
        }
        
        Pokemon p;
        strncpy(p.name, name, 11);
        p.name[11] = '\0';
        p.id = id;
        strncpy(p.types, types, 79);
        p.types[79] = '\0';
        
        pokedex[id] = p;
        return true;
    }

    bool pokeDel(int id) {
        if (id <= 0) {
            std::string err = "Argument Error: PM ID Invalid (" + std::to_string(id) + ")";
            throw ArgumentException(err.c_str());
        }
        if (pokedex.find(id) == pokedex.end()) {
            return false;
        }
        pokedex.erase(id);
        return true;
    }

    std::string pokeFind(int id) const {
        if (id <= 0) {
            std::string err = "Argument Error: PM ID Invalid (" + std::to_string(id) + ")";
            throw ArgumentException(err.c_str());
        }
        auto it = pokedex.find(id);
        if (it != pokedex.end()) {
            return std::string(it->second.name);
        }
        return "None";
    }

    std::string typeFind(const char *types) const {
        std::string s_types(types);
        if (s_types.empty()) {
            std::string err = "Argument Error: PM Type Invalid ()";
            throw ArgumentException(err.c_str());
        }
        std::vector<std::string> query_types;
        std::stringstream ss(s_types);
        std::string item;
        while (std::getline(ss, item, '#')) {
            if (std::find(VALID_TYPES.begin(), VALID_TYPES.end(), item) == VALID_TYPES.end()) {
                std::string err = "Argument Error: PM Type Invalid (" + item + ")";
                throw ArgumentException(err.c_str());
            }
            query_types.push_back(item);
        }
        
        std::vector<std::string> result_names;
        for (const auto& pair : pokedex) {
            std::string p_types(pair.second.types);
            std::vector<std::string> p_type_list;
            std::stringstream p_ss(p_types);
            std::string p_item;
            while (std::getline(p_ss, p_item, '#')) {
                p_type_list.push_back(p_item);
            }
            
            bool has_all = true;
            for (const auto& qt : query_types) {
                if (std::find(p_type_list.begin(), p_type_list.end(), qt) == p_type_list.end()) {
                    has_all = false;
                    break;
                }
            }
            if (has_all) {
                result_names.push_back(pair.second.name);
            }
        }
        
        if (result_names.empty()) {
            return "None";
        }
        
        std::string res = std::to_string(result_names.size()) + "\n";
        for (size_t i = 0; i < result_names.size(); ++i) {
            res += result_names[i];
            if (i != result_names.size() - 1) {
                res += "\n";
            }
        }
        return res;
    }

    float attack(const char *type, int id) const {
        std::string s_type(type);
        if (s_type.empty() || std::find(VALID_TYPES.begin(), VALID_TYPES.end(), s_type) == VALID_TYPES.end()) {
            std::string err = "Argument Error: PM Type Invalid (" + s_type + ")";
            throw ArgumentException(err.c_str());
        }
        if (id <= 0) {
            std::string err = "Argument Error: PM ID Invalid (" + std::to_string(id) + ")";
            throw ArgumentException(err.c_str());
        }
        
        auto it = pokedex.find(id);
        if (it == pokedex.end()) {
            return -1.0f;
        }
        
        std::string p_types(it->second.types);
        std::vector<std::string> p_type_list;
        std::stringstream p_ss(p_types);
        std::string p_item;
        while (std::getline(p_ss, p_item, '#')) {
            p_type_list.push_back(p_item);
        }
        
        float multiplier = 1.0f;
        for (const auto& def_type : p_type_list) {
            multiplier *= get_multiplier(s_type, def_type);
        }
        return multiplier;
    }

    int catchTry() const {
        if (pokedex.empty()) return 0;
        
        std::set<int> owned;
        std::set<std::string> owned_types;
        
        auto add_owned = [&](int id) {
            owned.insert(id);
            std::string types(pokedex.at(id).types);
            std::stringstream ss(types);
            std::string type;
            while (std::getline(ss, type, '#')) {
                owned_types.insert(type);
            }
        };
        
        add_owned(pokedex.begin()->first);
        
        bool changed = true;
        while (changed) {
            changed = false;
            for (const auto& pair : pokedex) {
                int target_id = pair.first;
                if (owned.find(target_id) != owned.end()) continue;
                
                bool can_catch = false;
                for (const std::string& op_type : owned_types) {
                    float mult = 1.0f;
                    std::string target_types(pair.second.types);
                    std::stringstream t_ss(target_types);
                    std::string t_type;
                    while (std::getline(t_ss, t_type, '#')) {
                        mult *= get_multiplier(op_type, t_type);
                    }
                    if (mult >= 2.0f) {
                        can_catch = true;
                        break;
                    }
                }
                
                if (can_catch) {
                    add_owned(target_id);
                    changed = true;
                }
            }
        }
        
        return owned.size();
    }

    struct iterator {
        std::map<int, Pokemon>* p_map;
        std::map<int, Pokemon>::iterator it;
        bool is_end;

        iterator() : p_map(nullptr), is_end(true) {}

        iterator(std::map<int, Pokemon>* m, std::map<int, Pokemon>::iterator i, bool end_flag = false) 
            : p_map(m), it(i), is_end(end_flag) {
            if (m && i == m->end()) {
                is_end = true;
            }
        }

        iterator &operator++() {
            if (!p_map) throw IteratorException("Iterator Error: Iterator Invalid");
            if (is_end) throw IteratorException("Iterator Error: Iterator Out of Bound");
            ++it;
            if (it == p_map->end()) is_end = true;
            return *this;
        }
        iterator &operator--() {
            if (!p_map) throw IteratorException("Iterator Error: Iterator Invalid");
            if (p_map->empty()) throw IteratorException("Iterator Error: Iterator Out of Bound");
            if (is_end) {
                it = p_map->end();
                --it;
                is_end = false;
            } else {
                if (it == p_map->begin()) throw IteratorException("Iterator Error: Iterator Out of Bound");
                --it;
            }
            return *this;
        }
        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        iterator operator--(int) {
            iterator tmp = *this;
            --(*this);
            return tmp;
        }
        iterator & operator = (const iterator &rhs) {
            p_map = rhs.p_map;
            it = rhs.it;
            is_end = rhs.is_end;
            return *this;
        }
        bool operator == (const iterator &rhs) const {
            if (p_map != rhs.p_map) return false;
            if (is_end && rhs.is_end) return true;
            if (is_end != rhs.is_end) return false;
            return it == rhs.it;
        }
        bool operator != (const iterator &rhs) const {
            return !(*this == rhs);
        }
        Pokemon & operator*() const {
            if (!p_map || is_end) throw IteratorException("Iterator Error: Iterator Invalid");
            return it->second;
        }
        Pokemon *operator->() const {
            if (!p_map || is_end) throw IteratorException("Iterator Error: Iterator Invalid");
            return &(it->second);
        }
    };

    iterator begin() {
        return iterator(&pokedex, pokedex.begin());
    }

    iterator end() {
        return iterator(&pokedex, pokedex.end(), true);
    }
};

#endif // SRC_HPP
