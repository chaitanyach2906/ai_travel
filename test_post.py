import urllib.request
import json

url = 'http://127.0.0.1:5000/api/generate'
data = {
    'destination': 'Tokyo',
    'mood': 'adventurous',
    'budget': 'moderate',
    'vibe': 'shrines',
    'days': 3,
    'travelers': 2
}

req = urllib.request.Request(url, data=json.dumps(data).encode('utf-8'), headers={'Content-Type': 'application/json'}, method='POST')

try:
    with urllib.request.urlopen(req) as response:
        print(f"Status: {response.status}")
        print(response.read().decode('utf-8'))
except urllib.error.HTTPError as e:
    print(f"HTTPError: {e.code} {e.reason}")
except Exception as e:
    print(f"Error: {e}")
