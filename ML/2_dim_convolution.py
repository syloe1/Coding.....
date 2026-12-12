import numpy as np 
def conv2d(image, kernel):
    H, W = image.shape 
    kH, kW = kernel.shape 

    out_h = H - kH + 1
    out_w = W - kW + 1

    output = np.zeros((out_h, out_w))
    for i in range(out_h):
        for j in range(out_w):
            output[i, j] = np.sum(image[i:i+kH, j:j+kW] * kernel)
    return output

image = np.array([
    [1, 2, 3, 0],
    [4, 5, 6, 1],
    [7, 8, 9, 2],
    [1, 2, 3, 4]
])
kernel = np.array([
    [1,0],
    [0,-1]
])
print(conv2d(image, kernel))