import tensorflow as tf
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
from sklearn.metrics import classification_report, confusion_matrix

from src.functions import *
from src.classes import *

def main():
        
    BASE_URL = "https://raw.githubusercontent.com/simpleLoc/SIMUL-dataset/refs/heads/master/data/by-person/"

    file_URLs = pd.read_csv("https://raw.githubusercontent.com/andynesse/DAT305/refs/heads/main/file_urls.csv", header=None)[0]
    data = load_data(BASE_URL, file_URLs)

    columns = {'Timestamp' : 'ts', ' Activity' : 'activity', ' AccelX_3' : 'aX', ' AccelY_3' : 'aY', ' AccelZ_3' : 'aZ', ' GyroX_3' : 'gX', ' GyroY_3' : 'gY', ' GyroZ_3' : 'gZ'}
    for i, df in enumerate(data):
        df = df.rename(columns=columns)
        df = df[list(columns.values())]
        print(df.describe())
        data[i] = df

    training_data = data[:53]
    validation_data = data[53 : 53 + 11]
    test_data = data[53 + 11:]
    print(f"""
    Files in each after splitted data:
    Training: {len(training_data)}
    Validation: {len(validation_data)}
    Test: {len(test_data)}
    """)

    windows_magnitudes_training = dfs_to_windows(training_data, window_by_magnitude, 'activity', [("acc", 'aX', 'aY', 'aZ'), ("gyro", 'gX', 'gY', 'gZ')])

    windows_magnitudes_validation = dfs_to_windows(validation_data, window_by_magnitude, 'activity', [("acc", 'aX', 'aY', 'aZ'), ("gyro", 'gX', 'gY', 'gZ')])

    windows_magnitudes_test = dfs_to_windows(test_data, window_by_magnitude, 'activity', [("acc", 'aX', 'aY', 'aZ'), ("gyro", 'gX', 'gY', 'gZ')])

    magnitude_data = TrainingData(
        windows_magnitudes_training,
        windows_magnitudes_validation,
        windows_magnitudes_test,
        'activity'
    )

    magnitude_classification_model = classification_model(magnitude_data.n_cols)
    magnitude_classification_history = magnitude_data.fit(magnitude_classification_model, early_stopping=True)

    pd.DataFrame(magnitude_classification_history.history).plot(figsize=(8, 5), grid=True)
    plt.show()

    print(magnitude_data.evaluate(magnitude_classification_model))


    magnitude_test = magnitude_data.test_targets.to_numpy().ravel()
    magnitude_pred = (magnitude_classification_model.predict(magnitude_data.test_predictors, verbose=0).ravel() >= 0.5).astype(int)

    print("Classification report for magnitudes:")
    print(classification_report(
        magnitude_test,
        magnitude_pred,
        target_names=["not walking", "walking"],
        digits=4
    ))

    print("Confusion matrix for magnitudes:")
    print(confusion_matrix(
        magnitude_test,
        magnitude_pred,
        labels=[0,1]
    ))

    magnitude_classification_model.save("model.keras")

    model = tf.keras.models.load_model("model.keras")

    converter = tf.lite.TFLiteConverter.from_keras_model(model)

    tflite_model = converter.convert()

    with open("model.tflite", "wb") as f:
        f.write(tflite_model)


if __name__ == "__main__":
    main()