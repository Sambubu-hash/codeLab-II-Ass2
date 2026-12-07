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
