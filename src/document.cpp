#include "se/document.hpp"  

namespace se {

std::string Document::get_filename() const {   
    return path_.filename().string();
}

}