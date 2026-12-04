#include <fstream>
#include <engine/map.hpp>


namespace game::map {


inline std::string to_string(BuildingType type) {
    switch (type) {
        case BuildingType::RESIDENTIAL:   return "BuildingType.RESIDENTIAL";
        case BuildingType::APARTMENT:     return "BuildingType.APARTMENT";
        case BuildingType::HOUSE:         return "BuildingType.HOUSE";
        case BuildingType::DORMITORY:     return "BuildingType.DORMITORY";
        case BuildingType::COMMERCIAL:    return "BuildingType.COMMERCIAL";
        case BuildingType::OFFICE:        return "BuildingType.OFFICE";
        case BuildingType::RETAIL:        return "BuildingType.RETAIL";
        case BuildingType::INDUSTRIAL:    return "BuildingType.INDUSTRIAL";
        case BuildingType::WAREHOUSE:     return "BuildingType.WAREHOUSE";
        case BuildingType::FARM:          return "BuildingType.FARM";
        case BuildingType::AGRICULTURAL:  return "BuildingType.AGRICULTURAL";
        case BuildingType::EDUCATION:     return "BuildingType.EDUCATION";
        case BuildingType::SCHOOL:        return "BuildingType.SCHOOL";
        case BuildingType::UNIVERSITY:    return "BuildingType.UNIVERSITY";
        case BuildingType::KINDERGARTEN:  return "BuildingType.KINDERGARTEN";
        case BuildingType::HEALTHCARE:    return "BuildingType.HEALTHCARE";
        case BuildingType::HOSPITAL:      return "BuildingType.HOSPITAL";
        case BuildingType::CLINIC:        return "BuildingType.CLINIC";
        case BuildingType::RELIGIOUS:     return "BuildingType.RELIGIOUS";
        case BuildingType::CHURCH:        return "BuildingType.CHURCH";
        case BuildingType::MOSQUE:        return "BuildingType.MOSQUE";
        case BuildingType::SYNAGOGUE:     return "BuildingType.SYNAGOGUE";
        case BuildingType::TEMPLE:        return "BuildingType.TEMPLE";
        case BuildingType::ENTERTAINMENT: return "BuildingType.ENTERTAINMENT";
        case BuildingType::RESTAURANT:    return "BuildingType.RESTAURANT";
        case BuildingType::HOTEL:         return "BuildingType.HOTEL";
        case BuildingType::SPORTS:        return "BuildingType.SPORTS";
        case BuildingType::CULTURAL:      return "BuildingType.CULTURAL";
        case BuildingType::PUBLIC:        return "BuildingType.PUBLIC";
        case BuildingType::GOVERNMENT:    return "BuildingType.GOVERNMENT";
        case BuildingType::CIVIC:         return "BuildingType.CIVIC";
        case BuildingType::TRANSPORT:     return "BuildingType.TRANSPORT";
        case BuildingType::PARKING:       return "BuildingType.PARKING";
        case BuildingType::MILITARY:      return "BuildingType.MILITARY";
        case BuildingType::SERVICE:       return "BuildingType.SERVICE";
        case BuildingType::STORAGE:       return "BuildingType.STORAGE";
        case BuildingType::OTHER:         return "BuildingType.OTHER";
    }

    throw std::string("Unknown BuildingType");
}

inline bool starts_with(const std::string& str, const std::string& prefix) {
    return str.size() >= prefix.size() && str.compare(0, prefix.size(), prefix) == 0;
}

inline BuildingType building_type_from_string(std::string_view str) {
    
    if (!starts_with(std::string{str}, "BuildingType."))
        throw std::string("Invalid BuildingType string");

    str.remove_prefix(13);

    static const std::unordered_map<std::string_view, BuildingType> types = {
        {"RESIDENTIAL", BuildingType::RESIDENTIAL},
        {"APARTMENT", BuildingType::APARTMENT},
        {"HOUSE", BuildingType::HOUSE},
        {"DORMITORY", BuildingType::DORMITORY},
        {"COMMERCIAL", BuildingType::COMMERCIAL},
        {"OFFICE", BuildingType::OFFICE},
        {"RETAIL", BuildingType::RETAIL},
        {"INDUSTRIAL", BuildingType::INDUSTRIAL},
        {"WAREHOUSE", BuildingType::WAREHOUSE},
        {"FARM", BuildingType::FARM},
        {"AGRICULTURAL", BuildingType::AGRICULTURAL},
        {"EDUCATION", BuildingType::EDUCATION},
        {"SCHOOL", BuildingType::SCHOOL},
        {"UNIVERSITY", BuildingType::UNIVERSITY},
        {"KINDERGARTEN", BuildingType::KINDERGARTEN},
        {"HEALTHCARE", BuildingType::HEALTHCARE},
        {"HOSPITAL", BuildingType::HOSPITAL},
        {"CLINIC", BuildingType::CLINIC},
        {"RELIGIOUS", BuildingType::RELIGIOUS},
        {"CHURCH", BuildingType::CHURCH},
        {"MOSQUE", BuildingType::MOSQUE},
        {"SYNAGOGUE", BuildingType::SYNAGOGUE},
        {"TEMPLE", BuildingType::TEMPLE},
        {"ENTERTAINMENT", BuildingType::ENTERTAINMENT},
        {"RESTAURANT", BuildingType::RESTAURANT},
        {"HOTEL", BuildingType::HOTEL},
        {"SPORTS", BuildingType::SPORTS},
        {"CULTURAL", BuildingType::CULTURAL},
        {"PUBLIC", BuildingType::PUBLIC},
        {"GOVERNMENT", BuildingType::GOVERNMENT},
        {"CIVIC", BuildingType::CIVIC},
        {"TRANSPORT", BuildingType::TRANSPORT},
        {"PARKING", BuildingType::PARKING},
        {"MILITARY", BuildingType::MILITARY},
        {"SERVICE", BuildingType::SERVICE},
        {"STORAGE", BuildingType::STORAGE},
        {"OTHER", BuildingType::OTHER}
    };

    auto it = types.find(str);

    if (it == types.end())
        throw std::invalid_argument("Unknown BuildingType: " + std::string(str));

    return it->second;
}



std::istream& operator>>(std::istream& in, Building& b) {
    std::string types;
    in >> types;
    b.type = building_type_from_string( types );
    size_t corner_count;       
    in >> corner_count;
    location::Location loc{};
    for( size_t i=0; i<corner_count; i++ ){
        location::Position pos;
        in >> pos.x;
        in >> pos.y;
        loc.position.x += pos.x;
        loc.position.y += pos.y;
        loc.corners.push_back(pos);
    } 

    loc.position.x /= loc.corners.size();
    loc.position.y /= loc.corners.size();

    b.location = loc;
    return in;
}


void Map::load_buildings( const char* path ){
    std::ifstream file{path};
    if( !file.is_open() )
        throw std::string{"load_building file cannot be opened: "} + path;

    size_t building_count;
    file >> building_count;
    for( size_t i=0;  i<building_count;  i++){
        Building b;
        file >> b;
        m_buildings.push_back(b);
    }

    file.close();
}


}
