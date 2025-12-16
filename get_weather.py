import requests
from datetime import datetime, timedelta
import csv

API_KEY = "a7bd7239c50c4db986481520250306"
LOCATION = "Hanoi"

def get_historical_weather(api_key, location, date):
    url = "http://api.weatherapi.com/v1/history.json"
    params = {
        "key": api_key,
        "q": location,
        "dt": date
    }
    response = requests.get(url, params=params)
    if response.status_code == 200:
        return response.json()
    else:
        print("Lỗi:", response.status_code, response.text)
        return None

def save_to_csv(filename, data_list):
    # data_list là list các dict chứa dữ liệu thời tiết mỗi ngày
    keys = data_list[0].keys()
    with open(filename, 'w', newline='', encoding='utf-8') as output_file:
        dict_writer = csv.DictWriter(output_file, keys)
        dict_writer.writeheader()
        dict_writer.writerows(data_list)
    print(f"Đã lưu dữ liệu vào file {filename}")

if __name__ == "__main__":
    weather_data_list = []

    for days_ago in range(7, 0, -1):
        date = (datetime.now() - timedelta(days=days_ago)).strftime('%Y-%m-%d')
        data = get_historical_weather(API_KEY, LOCATION, date)
        if data:
            day = data['forecast']['forecastday'][0]['day']
            weather_data_list.append({
                "date": date,
                "avg_temp_c": day['avgtemp_c'],
                "max_temp_c": day['maxtemp_c'],
                "min_temp_c": day['mintemp_c'],
                "avg_humidity": day['avghumidity'],
                "condition": day['condition']['text']
            })

    if weather_data_list:
        save_to_csv("hanoi_weather_7days.csv", weather_data_list)
