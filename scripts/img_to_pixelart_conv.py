import cv2
import numpy as np

def img_to_pixelart(image_path, pixelsW, pixelsH):
    img = cv2.bitwise_not(
        cv2.resize(
            cv2.imread(image_path, 0),
            (pixelsW, pixelsH)
        )
    )
    img_arr = np.array([1 if pixel < 16 else 0 for pixel in img.flatten()])
    return img_arr

def bit_art_to_bitmap_msb_first_as_bytes(bit_art, width, height):
    assert len(bit_art) == width * height
    assert width % 8 == 0

    bitmap = []

    for y in range(height):
        for x_byte in range(0, width, 8):
            byte = 0

            for bit_index in range(8):
                pixel = bit_art[y * width + x_byte + bit_index]
                byte |= pixel << (7 - bit_index)

            bitmap.append(byte)

    return bytes(bitmap)

def bitmap_to_cpp(bitmap, name):
    lines = []

    for i in range(0, len(bitmap), 12):
        chunk = bitmap[i:i+12]
        lines.append("    " + ", ".join(f"0x{b:02X}" for b in chunk))

    return (
        f"const unsigned char {name}[] PROGMEM = {{\n"
        + ",\n".join(lines)
        + "\n};"
    )


data = img_to_pixelart("charmander_2.jpg", 48, 48).reshape(48, 48)
bitmap = bit_art_to_bitmap_msb_first_as_bytes(data.flatten(), 48, 48)

print(bitmap_to_cpp(bitmap, "charmander_2_48x48"))

with open("charmander_2.txt", "w") as f:
    for row in data:
        f.write("".join(str(pixel) for pixel in row) + "\n")

with open("charmander_2.bin", "wb") as f:
    f.write(bitmap)