
import numpy as np

class SimpleRNN:
    def __init__(self, input_size, hidden_size, output_size):
        self.hidden_size = hidden_size

        # 初始化权重
        self.Wxh = np.random.randn(
            hidden_size, input_size
        ) * 0.1

        self.Whh = np.random.randn(
            hidden_size, hidden_size
        ) * 0.1

        self.Why = np.random.randn(
            output_size, hidden_size
        ) * 0.1

        self.bh = np.zeros((hidden_size, 1))
        self.by = np.zeros((output_size, 1))

    def forward(self, inputs):
        h = np.zeros((self.hidden_size, 1))

        hidden_states = []

        for x in inputs:
            # 当前输入变成列向量
            x = x.reshape(-1, 1)

            # RNN 核心计算
            h = np.tanh(
                self.Wxh @ x +
                self.Whh @ h +
                self.bh
            )

            hidden_states.append(h.copy())

        # 使用最后一个隐藏状态生成输出
        y = self.Why @ h + self.by

        return y, hidden_states


# 测试
np.random.seed(42)

rnn = SimpleRNN(
    input_size=2,
    hidden_size=3,
    output_size=1
)

# 4 个时间步，每个时间步有 2 个特征
inputs = [
    np.array([1.0, 0.5]),
    np.array([0.2, 0.8]),
    np.array([0.5, 0.1]),
    np.array([0.9, 0.3])
]

output, states = rnn.forward(inputs)

print("Output:")
print(output)

print("Hidden states:")
for i, h in enumerate(states):
    print(f"t={i+1}: {h.ravel()}")
