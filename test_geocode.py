import urllib.request
import urllib.parse
import json

def get_coords(city):
    url = f"https://nominatim.openstreetmap.org/search?q={urllib.parse.quote(city)}&format=json&limit=1"
    req = urllib.request.Request(url, headers={'User-Agent': 'TravelItineraryApp/1.0'})
    try:
        with urllib.request.urlopen(req) as response:
            data = json.loads(response.read().decode('utf-8'))
            if data:
                return float(data[0]['lat']), float(data[0]['lon'])
    except Exception as e:
        print("Error:", e)
    return 35.6895, 139.6917

print(get_coords('Paris, France'))
print(get_coords('New York'))
