#pragma once
class hilfsklasse
{

public:

    template<typename T>
    static T clamp(const T& value, const T& lower, const T& upper) {
        if (value < lower) return lower;
        if (value > upper) return upper;
        return value;
    }

};

