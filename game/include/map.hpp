#ifndef MAP_HPP
#define MAP_HPP

#include <istream>
#include <vector>
#include <location.hpp>
#include <cstdint>


#include <string>
#include <string_view>
#include <stdexcept>
#include <unordered_map>
#include <render/glm/vec3.hpp>


namespace game::map{



enum class BuildingType {
    RESIDENTIAL,
    APARTMENT,
    HOUSE,
    DORMITORY,
    COMMERCIAL,
    OFFICE,
    RETAIL,
    INDUSTRIAL,
    WAREHOUSE,
    FARM,
    AGRICULTURAL,
    EDUCATION,
    SCHOOL,
    UNIVERSITY,
    KINDERGARTEN,
    HEALTHCARE,
    HOSPITAL,
    CLINIC,
    RELIGIOUS,
    CHURCH,
    MOSQUE,
    SYNAGOGUE,
    TEMPLE,
    ENTERTAINMENT,
    RESTAURANT,
    HOTEL,
    SPORTS,
    CULTURAL,
    PUBLIC,
    GOVERNMENT,
    CIVIC,
    TRANSPORT,
    PARKING,
    MILITARY,
    SERVICE,
    STORAGE,
    OTHER
};


inline glm::vec3 hex_to_color(std::string_view hex) {
    if (hex.size() != 7 || hex[0] != '#')
        throw std::invalid_argument("Invalid hex color");

    auto channel = [&](size_t offset) {
        return std::stoi(std::string(hex.substr(offset, 2)), nullptr, 16) / 255.0f;
    };

    return {
        channel(1),
        channel(3),
        channel(5)
    };
}

inline glm::vec3 get_color(BuildingType type) {
    switch (type) {
        case BuildingType::RESIDENTIAL:   return hex_to_color("#D98282");
        case BuildingType::APARTMENT:     return hex_to_color("#C96B6B");
        case BuildingType::HOUSE:         return hex_to_color("#E69A9A");
        case BuildingType::DORMITORY:     return hex_to_color("#B85C5C");
        case BuildingType::COMMERCIAL:    return hex_to_color("#729FCF");
        case BuildingType::OFFICE:        return hex_to_color("#4D85C5");
        case BuildingType::RETAIL:        return hex_to_color("#8AB4E0");
        case BuildingType::INDUSTRIAL:    return hex_to_color("#526D82");
        case BuildingType::WAREHOUSE:     return hex_to_color("#607D8B");
        case BuildingType::FARM:          return hex_to_color("#A5A66A");
        case BuildingType::AGRICULTURAL:  return hex_to_color("#C1B66A");
        case BuildingType::EDUCATION:     return hex_to_color("#9B8AC4");
        case BuildingType::SCHOOL:        return hex_to_color("#A58BC7");
        case BuildingType::UNIVERSITY:    return hex_to_color("#8064A2");
        case BuildingType::KINDERGARTEN:  return hex_to_color("#C2A0D6");
        case BuildingType::HEALTHCARE:    return hex_to_color("#E88C8C");
        case BuildingType::HOSPITAL:      return hex_to_color("#D9534F");
        case BuildingType::CLINIC:        return hex_to_color("#F0A0A0");
        case BuildingType::RELIGIOUS:     return hex_to_color("#A88C65");
        case BuildingType::CHURCH:        return hex_to_color("#B99A70");
        case BuildingType::MOSQUE:        return hex_to_color("#8EAA91");
        case BuildingType::SYNAGOGUE:     return hex_to_color("#8E9BC4");
        case BuildingType::TEMPLE:        return hex_to_color("#C49B75");
        case BuildingType::ENTERTAINMENT: return hex_to_color("#F4D35E");
        case BuildingType::RESTAURANT:    return hex_to_color("#F2B84B");
        case BuildingType::HOTEL:         return hex_to_color("#E8A45B");
        case BuildingType::SPORTS:        return hex_to_color("#B5C96A");
        case BuildingType::CULTURAL:      return hex_to_color("#D5A5D5");
        case BuildingType::PUBLIC:        return hex_to_color("#A0A0A0");
        case BuildingType::GOVERNMENT:    return hex_to_color("#777777");
        case BuildingType::CIVIC:         return hex_to_color("#929292");
        case BuildingType::TRANSPORT:     return hex_to_color("#5F9EA0");
        case BuildingType::PARKING:       return hex_to_color("#808080");
        case BuildingType::MILITARY:      return hex_to_color("#65734B");
        case BuildingType::SERVICE:       return hex_to_color("#A0A0A0");
        case BuildingType::STORAGE:       return hex_to_color("#8C8C8C");
        case BuildingType::OTHER:         return hex_to_color("#BBBBBB");
    }

    throw std::invalid_argument("Unknown BuildingType color");
}


struct Building{
    BuildingType type; // TODO refactor to enum
    location::Location location;
};

std::istream& operator>>(std::istream& in, Building& b);


typedef uint32_t Building_idx;


class Map{

    std::vector<Building> m_buildings;

public:

    void load_buildings( const char* path ); 
    Building_idx building_count() const { return (Building_idx)m_buildings.size(); }
    Building& building(Building_idx i) {
        if ( i >= m_buildings.size() )
            throw std::string{"building index out of range"};
        return m_buildings[i];
    }

    const Building& building(Building_idx i)const {
        if ( i >= m_buildings.size() )
            throw std::string{"building index out of range"};
        return m_buildings[i];
    }


};


}


#endif
