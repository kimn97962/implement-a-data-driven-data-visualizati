#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <algorithm>

struct DataPoint {
    std::string category;
    double value;
};

struct VisualizationOptions {
    std::string title;
    std::string xAxisLabel;
    std::string yAxisLabel;
};

class DataAnalyzer {
public:
    DataAnalyzer(const std::string& filename) {
        loadFile(filename);
    }

    void visualize(const VisualizationOptions& options) {
        // Implement data visualization logic here
        std::cout << "Visualizing data...\n";
        std::cout << "Title: " << options.title << "\n";
        std::cout << "X-axis label: " << options.xAxisLabel << "\n";
        std::cout << "Y-axis label: " << options.yAxisLabel << "\n";

        for (const auto& point : dataPoints) {
            std::cout << "Category: " << point.category << ", Value: " << point.value << "\n";
        }
    }

private:
    void loadFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file) {
            std::cerr << "Error: unable to open file " << filename << std::endl;
            return;
        }

        std::string line;
        while (std::getline(file, line)) {
            size_t commaPos = line.find(',');
            if (commaPos == std::string::npos) {
                std::cerr << "Error: invalid file format" << std::endl;
                return;
            }

            std::string category = line.substr(0, commaPos);
            double value = std::stod(line.substr(commaPos + 1));

            dataPoints.push_back({category, value});
        }
    }

    std::vector<DataPoint> dataPoints;
};

int main() {
    DataAnalyzer analyzer("data.csv");
    VisualizationOptions options{
        "Data Visualization",
        "Category",
        "Value"
    };

    analyzer.visualize(options);

    return 0;
}