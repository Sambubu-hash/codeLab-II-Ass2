#include "WeatherService.h"

bool WeatherService::loadApiKey() {
	// The key is kept in a separate file so it is not uploaded to GitHub.
	if (!ofFile::doesFileExist("config.json")) {
		return false;
	}
	ofJson config = ofLoadJson("config.json");
	apiKey = config.value("apiKey", "");

	// The example file says YOUR_API_KEY_HERE, which isn't a real key.
	return apiKey != "" && apiKey != "YOUR_API_KEY_HERE";
}

bool WeatherService::getWeather(std::string city) {
	// 1. Build the web address (URL) for the request.
	//    Spaces aren't allowed in a URL, so "New York" becomes "New%20York".
	ofStringReplace(city, " ", "%20");
	std::string url = "https://api.weatherapi.com/v1/forecast.json?key=" + apiKey
		+ "&q=" + city + "&days=3";

	// 2. Send the request and wait for the reply.
	ofHttpResponse response = ofLoadURL(url);

	// A status of 0 or less means we couldn't reach the website at all.
	if (response.status <= 0) {
		errorMessage = "Could not connect. Check your internet connection.";
		return false;
	}

	// 3. Turn the reply text into JSON.
	ofJson json;
	try {
		json = ofJson::parse(response.data.getText());
	} catch (...) {
		errorMessage = "The reply from the weather service could not be read.";
		return false;
	}

	
    // 4. If the API sent back an error, show a helpful message.
	//    The error codes come from the WeatherAPI documentation.
	if (json.contains("error")) {
		int code = json["error"]["code"];
		if (code == 1006) {
			errorMessage = "City not found. Check the spelling and try again.";
		} else if (code == 2006) {
			errorMessage = "The API key is not valid. Check config.json.";
		} else if (code == 2007) {
			errorMessage = "The monthly limit of API calls has been used up.";
		} else {
			errorMessage = "Error from the weather service: "
				+ json["error"]["message"].get<std::string>();
		}
		return false;
	}

	// 5. Copy the values we need from the JSON into our WeatherData struct.
	//    If a value is missing or the wrong type, the catch block runs instead of crashing.
	try {
		data.city = json["location"]["name"];
		data.country = json["location"]["country"];
		data.localTime = json["location"]["localtime"];
		data.tempC = json["current"]["temp_c"];
		data.feelsLikeC = json["current"]["feelslike_c"];
		data.condition = json["current"]["condition"]["text"];
		data.humidity = json["current"]["humidity"];
		data.windKph = json["current"]["wind_kph"];

		// The forecast is a list (array) of days, so we loop through it.
		data.forecast.clear();
		for (auto & day : json["forecast"]["forecastday"]) {
			DayForecast f;
			f.date = day["date"];
			f.maxTempC = day["day"]["maxtemp_c"];
			f.minTempC = day["day"]["mintemp_c"];
			f.condition = day["day"]["condition"]["text"];
			data.forecast.push_back(f);
		}
	} catch (...) {
		errorMessage = "Some weather data was missing.";
		return false;
	}

	return true;
}
