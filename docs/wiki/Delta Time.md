
# 1. Delta Time이란?

Delta Time($\Delta t$)은 **두 시점 사이의 시간 차이**를 의미.

 $$\Delta t = t_{current} - t_{previous}$$
>[!NOTE]
게임 루프에서는 **이전 프레임**과 **현재 프레임**사이의 경과 시간을 의미.

![60FPS](./Images/60FPS.png)

## FPS(Frame Per Second)

1초 동안 처리하는 프레임의 개수. 프레임 간격이 일정하다고 가정하면 다음 관계가 성립한다.

$$\Delta t = \frac{1}{FPS}$$

| FPS | Delta Time |
| --- | ---------- |
| 1   | 1          |
| 10  | 0.1        |
| 30  | 0.33333    |
| 60  | 0.16667    |
| 120 | 0.008333   |
| 144 | 0.006944   |

# 2. 왜 Delta Time을 곱하는가?

물리학의 속도 공식을 생각하면 쉽다.

## 2.1 예시. 이동 속도

자동차가 초당 10m를 이동한다고 가정
$$v = 10m/s$$
그렇다면 시간에 따른 이동 거리는
$$s = v \times t$$

| 경과 시간 | 계산               | 이동 거리 |
| ----- | ---------------- | ----- |
| 1초    | 10 $\times$ 1    | 10m   |
| 0.5초  | 10 $\times$ 5    | 5m    |
| 0.1초  | 10 $\times$ 0.1  | 1m    |
| 0.01초 | 10 $\times$ 0.01 | 0.1m  |

시간이 적게 흐를수록 이동 거리도 작아진다.

게임에서 한 프레임 동안 Object가 이동해야 하는 거리도 같은 원리로 계산
$$\Delta x = v \times \Delta t$$
```cpp
o.position.x += move_speed * app.dt;
```

이때 move_speed는 프레임당 이동 속도가 아니라 **초당 이동 속도**를 의미하게 된다.

# 3. Delta Time을 사용하지 않는 경우

```cpp
o.angle -= 1.f;
```

![[No_Delta.png]]

이를 수식으로 표현하면
$$ 1초 동안의 회전량 = 프레임당 회전량 \times FPS = 1 \times FPS$$
따라서 FPS가 증가할수록 회전량도 증가한다.

이러한 현상이 **프레임률 의존성(Frame Rate Dependency)** 이다.

# Delta Time을 사용하는 경우

```cpp
constexpr float rotate_speed = toRadians(90.f);

if (app.down(GLFW_KEY_E))
{
    o.angle += rotate_speed * app.dt;
}
```

## 4.1 예. 4 fps인 경우

1초에 4번의 갱신이 일어나므로,
$$\Delta t = \frac{1}{4} = 0.25s$$
한 프레임 동안 회전하는 각도는
$$90\degree \times 0.25 = 22.5\degree$$
