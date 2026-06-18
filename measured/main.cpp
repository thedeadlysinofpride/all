#include <cpr/cpr.h>
#include <fmt/core.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <optional>
#include <ostream>
#include <string>
#include <vector>

struct Coordinates {
  double latitude;
  double longitude;
};

std::string urlEncodeSpaces(const std::string &tokens) {
  std::string url;

  for (char token : tokens) {
    if (token == ' ') {
      url += "%20";
    } else {
      url += token;
    }
  }

  return url;
}

std::vector<std::string> getUserInput() {
  std::vector<std::string> userInput;
  std::string cityInput, countryInput;

  std::cout << "City? \n> ";
  std::getline(std::cin, cityInput);
  std::cout << "Country? \n> ";
  std::getline(std::cin, countryInput);

  userInput.push_back(cityInput);
  userInput.push_back(countryInput);

  return userInput;
}

std::optional<Coordinates> requestCordinates(std::string city,
                                             std::string country) {
  std::string urlCity = urlEncodeSpaces(city);

  std::string requestFormat = fmt::format(
      "https://geocoding-api.open-meteo.com/v1/search?name={}&country={}",
      urlCity, country);

  cpr::Response res = cpr::Get(cpr::Url{requestFormat});

  auto jData = nlohmann::json::parse(res.text);

  // std::cout << jData.dump(2) << std::endl;

  if (jData.empty() || !jData.contains("results") || jData["results"].empty()) {
    std::cout << "No results found" << std::endl;
    return std::nullopt;
  }

  Coordinates coordinates;

  coordinates.longitude = jData["results"][0]["longitude"];
  coordinates.latitude = jData["results"][0]["latitude"];

  return coordinates;
}

std::optional<double> requestWeather() {
  std::vector<std::string> userInput = getUserInput();

  std::optional<Coordinates> coordinates =
      requestCordinates(userInput.at(0), userInput.at(1));

  std::string requestFormat =
      fmt::format("https://api.open-meteo.com/v1/"
                  "forecast?latitude={}&longitude={}&current_weather=true",
                  coordinates->latitude, coordinates->longitude);

  cpr::Response res = cpr::Get(cpr::Url{requestFormat});

  auto jData = nlohmann::json::parse(res.text);

  if (jData.empty() || !jData.contains("current_weather")) {
    std::cout << "Failed to get coordinates" << std::endl;
    return std::nullopt;
  }

  double temperature = jData["current_weather"]["temperature"];

  std::cout << jData.dump(2) << std::endl;

  return temperature;
}

int main() {
  std::optional<double> temperature = requestWeather();

  if (!temperature) {
    std::cout << "Could not fetch temperature\n";
    return 1;
  }

  std::cout << "temperature: " << *temperature << std::endl;

  return 0;
}
