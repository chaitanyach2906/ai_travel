import requests
import json

def fetch_real_places(query_keyword, destination, limit):
    try:
        url = "https://nominatim.openstreetmap.org/search"
        params = {
            'q': f"{query_keyword} in {destination}",
            'format': 'json',
            'limit': limit
        }
        headers = {'User-Agent': 'TravelAppItinerary/1.0 (contact@example.com)'}
        print(f"URL: {url} with params {params}")
        response = requests.get(url, params=params, headers=headers, timeout=10)
        response.raise_for_status()
        data = response.json()
        res = []
        for item in data:
            name = item.get("name", "Unknown")
            res.append({
                "name": name,
                "lat": float(item["lat"]),
                "lng": float(item["lon"]),
                "display_name": item.get("display_name")
            })
        return res
    except Exception as e:
        print(f"Search failed for {query_keyword}: {e}")
        return []

print(json.dumps(fetch_real_places("hotel", "Tokyo", 5), indent=2))
print(json.dumps(fetch_real_places("tourism", "Kyoto", 5), indent=2))
