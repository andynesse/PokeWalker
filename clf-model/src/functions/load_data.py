import pandas as pd

# Using usecols to only save the cols needed
# reduces the df memory usage by 12.25.
# Using float32/category datatypes further
# reduces df memory usage by 2.2.
# So using both reduces the memory usage by
# around 27:
#   res_mem = orig_mem / 27
#
def load_data(base, file_urls):
    data = []
    n = len(file_urls)
    count = 0
    cols = ['Timestamp', ' Activity', ' AccelX_3', ' AccelY_3', ' AccelZ_3', ' GyroX_3', ' GyroY_3', ' GyroZ_3']
    dtypes = {col:'float32' for col in cols}
    dtypes[' Activity'] = 'category'
    print(dtypes)
    for url in file_urls:
        df = pd.read_csv(base + url, usecols=cols, dtype=dtypes)
        data.append(df)
        count +=1
        print(f"\r{count}/{n} files loaded..", end="", flush=True)

    return data