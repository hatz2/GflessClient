#pragma once

#include <algorithm>
#include <cctype>
#include <string>
#include <string_view>
#include <vector>

namespace ServerName
{
    inline bool isNameCharacter(unsigned char ch)
    {
        return std::isalnum(ch) || ch == '-';
    }

    inline bool containsName(std::string_view label, std::string_view name)
    {
        if (name.empty())
            return false;

        auto start = label.begin();
        while (start != label.end()) {
            const auto match = std::search(start, label.end(), name.begin(), name.end(),
                [](unsigned char left, unsigned char right) {
                    return std::tolower(left) == std::tolower(right);
                });
            if (match == label.end())
                return false;

            const auto end = match + name.size();
            if ((match == label.begin() || !isNameCharacter(match[-1])) &&
                (end == label.end() || !isNameCharacter(*end)))
                return true;
            start = match + 1;
        }
        return false;
    }

    inline int findUniqueRow(const std::vector<std::string>& labels, std::string_view name)
    {
        int row = -1;
        for (std::size_t index = 0; index < labels.size(); ++index) {
            const auto& label = labels[index];
            if (containsName(label, name) ||
                (name == "Undercity" && containsName(label, "EU-Undercity")) ||
                (name == "Dragonveil" && (containsName(label, "EU-Dragonveil") ||
                                          containsName(label, "EN-Dragonveil"))) ||
                (name == "FrostTale" && containsName(label, "FrosTale"))) {
                if (row >= 0)
                    return -1;
                row = static_cast<int>(index);
            }
        }
        return row;
    }
}
