import pandas as pd
import numpy as np
from sklearn.ensemble import RandomForestRegressor
from sklearn.multioutput import MultiOutputRegressor
from sklearn.metrics import mean_squared_error
import joblib
import matplotlib.pyplot as plt
from sklearn.tree import export_text

# Đọc dữ liệu
df = pd.read_csv('Hanoi_weather_2months.csv', parse_dates=['date'])

# Sắp xếp dữ liệu theo ngày
df = df.sort_values('date').reset_index(drop=True)

# Tạo cột mục tiêu: nhiệt độ và độ ẩm ngày tiếp theo
df['target_avg_temp_c'] = df['avg_temp_c'].shift(-1)
df['target_avg_humidity'] = df['avg_humidity'].shift(-1)

# Xóa dòng cuối (do bị NaN ở target)
df = df[:-1]

# Tạo biến thời gian
df['dayofyear'] = df['date'].dt.dayofyear

# One-Hot Encoding cho điều kiện thời tiết
condition_dummies = pd.get_dummies(df['condition_vi'], prefix='cond')
df = pd.concat([df, condition_dummies], axis=1)

# Danh sách đặc trưng đầu vào
features = ['avg_temp_c', 'max_temp_c', 'min_temp_c', 'avg_humidity', 'dayofyear'] + list(condition_dummies.columns)

# Đầu vào và đầu ra
X = df[features]
Y = df[['target_avg_temp_c', 'target_avg_humidity']]

# Tách train/test (80/20)
split_index = int(len(df) * 0.8)
X_train, X_test = X.iloc[:split_index], X.iloc[split_index:]
Y_train, Y_test = Y.iloc[:split_index], Y.iloc[split_index:]

# Huấn luyện mô hình nhiều đầu ra
base_model = RandomForestRegressor(n_estimators=200, random_state=42)
multi_model = MultiOutputRegressor(base_model)
multi_model.fit(X_train, Y_train)

# Dự đoán
Y_pred = multi_model.predict(X_test)

# Tính RMSE cho từng biến
rmse_temp = np.sqrt(mean_squared_error(Y_test.iloc[:, 0], Y_pred[:, 0]))
rmse_humidity = np.sqrt(mean_squared_error(Y_test.iloc[:, 1], Y_pred[:, 1]))

print(f"RMSE Nhiệt độ: {rmse_temp:.3f}")
print(f"RMSE Độ ẩm: {rmse_humidity:.3f}")

# Vẽ biểu đồ
dates = df['date'].iloc[split_index:]

plt.figure(figsize=(14, 6))

# Biểu đồ nhiệt độ
plt.subplot(1, 2, 1)
plt.plot(dates, Y_test.iloc[:, 0], label='Thực tế Nhiệt độ')
plt.plot(dates, Y_pred[:, 0], label='Dự báo Nhiệt độ')
plt.title('Nhiệt độ trung bình ngày tiếp theo')
plt.xlabel('Ngày')
plt.ylabel('Nhiệt độ (°C)')
plt.legend()
plt.xticks(rotation=45)
plt.grid(True)

# Biểu đồ độ ẩm
plt.subplot(1, 2, 2)
plt.plot(dates, Y_test.iloc[:, 1], label='Thực tế Độ ẩm')
plt.plot(dates, Y_pred[:, 1], label='Dự báo Độ ẩm')
plt.title('Độ ẩm trung bình ngày tiếp theo')
plt.xlabel('Ngày')
plt.ylabel('Độ ẩm (%)')
plt.legend()
plt.xticks(rotation=45)
plt.grid(True)

plt.tight_layout()
plt.show()

# ✅ Lưu mô hình
joblib.dump(multi_model, 'weather_humidity_model.pkl')
print("✅ Mô hình nhiều đầu ra đã được lưu vào weather_humidity_model.pkl")
from sklearn.tree import export_text

filename = "multi_trees_structure.txt"
with open(filename, "w", encoding="utf-8") as f:
    for output_idx, estimator in enumerate(multi_model.estimators_):
        output_name = '🌡️ Nhiệt độ' if output_idx == 0 else '💧 Độ ẩm'
        f.write(f"\n=== Mô hình con dự báo {output_name} ===\n")
        for i, tree in enumerate(estimator.estimators_):
            f.write(f"\n🌲 Cây số {i+1}:\n")
            f.write(export_text(tree, feature_names=features))
            f.write("\n" + "="*80 + "\n")

print(f"✅ Đã xuất toàn bộ cây ra file: {filename}")
