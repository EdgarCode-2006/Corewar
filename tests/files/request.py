import requests

url = "http://82.66.93.2:8000/to_asm"

files = {'file': open('test.cor', 'rb')}

response = requests.post(url, files=files)

print(response.status_code)
print(response.text)

if response.status_code == 200:
    print(response.content)
    with open('output.s', 'wb') as f:
        f.write(response.content)
