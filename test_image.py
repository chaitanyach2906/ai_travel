import urllib.request
import urllib.parse
import json

def get_hotel_image(hotel_name):
    # Free method: search wikimedia commons
    search_url = f"https://en.wikipedia.org/w/api.php?action=query&prop=pageimages&format=json&piprop=original&titles={urllib.parse.quote(hotel_name)}"
    req = urllib.request.Request(search_url, headers={'User-Agent': 'TravelItineraryApp/1.0'})
    try:
        with urllib.request.urlopen(req) as response:
            data = json.loads(response.read().decode('utf-8'))
            pages = data['query']['pages']
            for page_id, page_data in pages.items():
                if 'original' in page_data:
                    return page_data['original']['source']
    except Exception as e:
        print("Error:", e)
    
    # Fallback to general city search
    return None

print(get_hotel_image("Ritz Paris"))
print(get_hotel_image("Burj Al Arab"))
print(get_hotel_image("Some Fake Hotel Tokyo"))
