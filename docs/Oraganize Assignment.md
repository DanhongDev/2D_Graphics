
# Roadmap

```mermaid
flowchart TD
    A1["<b>A1 — Mesh & Shader</b><br/>VAO, VBO, EBO, Shader Program<br/>정점 데이터와 렌더링의 기본 구조 구축"]
    A2["<b>A2 — Model Transformation</b><br/>Translation, Rotation, Scale<br/>Object의 위치, 회전, 크기 변환"]
    A3["<b>A3 — Camera Transformation</b><br/>View Matrix, Camera-to-Clip Space<br/>월드 공간을 카메라 기준으로 변환"]
    A4["<b>A4 — Texture Mapping</b><br/>Texture, UV, Sampler, Texture Atlas<br/>Object 표면에 이미지 매핑 및 Sprite 렌더링"]

    A1 --> A2
    A2 --> A3
    A3 --> A4

    classDef stage1 fill:#DCEEFF,stroke:#2463A6,color:#111111,stroke-width:2px;
    classDef stage2 fill:#EDE0FA,stroke:#7952B3,color:#111111,stroke-width:2px;
    classDef stage3 fill:#E2F5D8,stroke:#388E3C,color:#111111,stroke-width:2px;
    classDef stage4 fill:#FFE7CC,stroke:#D17B0F,color:#111111,stroke-width:2px;

    class A1 stage1;
    class A2 stage2;
    class A3 stage3;
    class A4 stage4;

    linkStyle 0 stroke:#666666,stroke-width:2px;
    linkStyle 1 stroke:#666666,stroke-width:2px;
    linkStyle 2 stroke:#666666,stroke-width:2px;
```

## A1 — Mesh 생성과 Indexed Rendering

```mermaid
flowchart TD

    subgraph CPU["C++ / CPU (데이터 준비 및 설정)"]
        direction TB

        A11("<b>A1.1 — houseVertices()</b><br/>정점(Position / Color) 정의")
        A12("<b>A1.2 — houseIndices()</b><br/>삼각형 인덱스 정의")

        A13("<b>A1.3 — VBO / EBO</b><br/>버퍼 생성 · 데이터 업로드<br/>glCreateBuffers()<br/>glNamedBufferStorage()")

        A14("<b>A1.4 — VAO 생성 · 연결</b><br/>VBO → Binding[0], EBO → VAO<br/>glCreateVertexArrays()<br/>glVertexArrayVertexBuffer()<br/>glVertexArrayElementBuffer()")

        A15("<b>A1.5 — Attribute 설정</b><br/>Attribute[0] : Position (vec2)<br/>Attribute[1] : Color (vec3)<br/>Format · Binding · Enable<br/>glVertexArrayAttribFormat()<br/>glVertexArrayAttribBinding()<br/>glEnableVertexArrayAttrib()")

        A11 --> A13
        A12 --> A13
        A13 --> A14
        A14 --> A15
    end

    subgraph GPU["GLSL / GPU (렌더링 파이프라인)"]
        direction TB

        A16("<b>A1.6 — Indexed Draw</b><br/>glBindVertexArray()<br/>glDrawElements()")

        VS("<b>Vertex Shader</b><br/>정점 데이터 처리 (위치 변환 등)")

        RS("<b>Rasterizer</b><br/>삼각형을 화면의 Fragment로 변환")

        FS("<b>Fragment Shader</b><br/>각 Fragment의 색상 계산")

        FB("<b>Framebuffer</b><br/>최종 색상을 저장하여 화면에 출력")

        A16 --> VS
        VS --> RS
        RS --> FS
        FS --> FB
    end

    A15 --> A16

    classDef blue fill:#DCEEFF,stroke:#2463A6,color:#111111,stroke-width:1.5px
    classDef green fill:#E2F5D8,stroke:#388E3C,color:#111111,stroke-width:1.5px
    classDef purple fill:#EDE0FA,stroke:#7952B3,color:#111111,stroke-width:1.5px

    class A11,A12,VS,RS,FS blue
    class A13,A14,A15,FB green
    class A16 purple

    style CPU fill:none,stroke:#34516F,stroke-width:1.5px,stroke-dasharray:5 5
    style GPU fill:none,stroke:#34516F,stroke-width:1.5px,stroke-dasharray:5 5
```

| 과제       | 역할                                                                      |
| -------- | ----------------------------------------------------------------------- |
| A1.1 | 집(House)의 벽, 지붕, 문, 창문을 구성하는 정점의 Position과 Color 데이터 정의                 |
| A1.2 | 정점 인덱스(Index)를 이용하여 각 도형을 삼각형으로 구성하고 연결 순서 정의                           |
| A1.3 | VBO/EBO 객체 생성 및 정점·인덱스 데이터를 GPU Buffer Storage에 업로드                     |
| A1.4 | VAO 생성 및 VBO를 Binding[0]에, EBO를 VAO에 연결                                 |
| A1.5 | VAO의 Attribute[0] = Position, Attribute[1] = Color의 형식·Binding 설정 및 활성화 |
| A1.6 | VAO 바인딩 및 `glDrawElements()`를 이용한 인덱스 기반 렌더링                            |

## A2 — Model Transformation

```mermaid
flowchart TD

    subgraph CPU["C++ / CPU (객체 및 변환 행렬 설정)"]
        direction TB

        A1("<b>A1 — Mesh</b><br/>공유 Mesh<br/>Position / Color")

        A23("<b>A2.3 — makeObjects()</b><br/>Object 3개 생성<br/>Position / Angle / Size")

        A24("<b>A2.4 — updateObject()</b><br/>Input × dt / Reset")

        A21A("<b>A2.1a — Translation</b><br/>T(x, y)")
        A21B("<b>A2.1b — Rotation</b><br/>R(θ)")
        A21C("<b>A2.1c — Scaling</b><br/>S(sx, sy)")

        A22("<b>A2.2 — modelMatrix()</b><br/>Mmodel = T × R × S / S × R × T")

        A25("<b>A2.5 — drawObject() / Uniform Upload</b><br/>glProgramUniformMatrix3fv() → uModel")

        A1 --> A23
        A23 --> A24

        A24 --> A21A
        A24 --> A21B
        A24 --> A21C

        A21A --> A22
        A21B --> A22
        A21C --> A22

        A22 --> A25
    end

    subgraph GPU["GLSL / GPU (렌더링 파이프라인)"]
        direction TB

        A26("<b>A2.6 — Vertex Shader</b><br/>position = uModel × vec3(aPosition, 1)<br/>gl_Position = vec4(position.xy, 0, 1)<br/>vColor = aColor")

        FIXED("<b>Fixed-function Pipeline</b><br/>Clip → NDC → Viewport → Rasterizer<br/>vColor 보간")

        FS("<b>Fragment Shader</b><br/>보간된 vColor 사용")

        A26 --> FIXED
        FIXED --> FS
    end

    OUTPUT("<b>fragColor</b>")

    A1 --> A26
    A25 --> A26
    FS --> OUTPUT

    classDef blue fill:#DCEEFF,stroke:#2463A6,color:#111111,stroke-width:1.5px
    classDef green fill:#E2F5D8,stroke:#388E3C,color:#111111,stroke-width:1.5px
    classDef purple fill:#EDE0FA,stroke:#7952B3,color:#111111,stroke-width:1.5px
    classDef gray fill:#F0F0F0,stroke:#888888,color:#111111,stroke-width:1.5px

    class A1,A26 blue
    class A23,A24,FS green
    class A21A,A21B,A21C,A22,A25 purple
    class FIXED,OUTPUT gray

    style CPU fill:none,stroke:#888888,stroke-width:1.5px,stroke-dasharray:5 5
    style GPU fill:none,stroke:#888888,stroke-width:1.5px,stroke-dasharray:5 5
```

| 과제    | 역할                                     |
| ----- | -------------------------------------- |
| A2.1a | 이동 행렬 생성                               |
| A2.1b | 회전 행렬 생성                               |
| A2.1c | 크기 변환 행렬 생성                            |
| A2.2  | TRS / SRT 행렬 결합                        |
| A2.3  | 동일한 Mesh를 공유하는 Object 생성               |
| A2.4  | 입력 및 dt 기반 Object 상태 갱신                |
| A2.5  | Model Matrix 계산 및 Uniform 전달, Mesh 렌더링 |
| A2.6  | 각 정점에 Model Matrix 적용                  |

## A3 — Camera Transformation

```mermaid
flowchart TD

    subgraph CPU["C++ / CPU (월드 및 카메라 설정)"]
        direction TB

        A34("<b>A3.4 — makeWorld()</b><br/>Object / Mesh / TRS")

        MODEL("<b>Model Matrix — A2</b><br/>M = T × R × S")

        A33("<b>A3.3 — updateCamera()</b><br/>Position / Angle / Height")

        A31("<b>A3.1 — viewMatrix()</b><br/>V = R⁻¹ × T⁻¹")

        A32("<b>A3.2 — cameraToClipSpace()</b><br/>P = Scale(2/W, 2/H)")

        A37("<b>A3.7 — glViewport()</b><br/>Framebuffer Width / Height")

        UMODEL("<b>Model Matrix Upload — A2</b><br/>uModel<br/>glProgramUniformMatrix3fv()")

        A35("<b>A3.5 — uploadCamera()</b><br/>uView / uCameraToClipSpace<br/>aspect = width / height")

        A34 --> MODEL
        MODEL --> UMODEL

        A33 --> A31
        A33 --> A32

        A31 --> A35
        A32 --> A35
    end

    subgraph GPU["GLSL / GPU (렌더링 파이프라인)"]
        direction TB

        A36("<b>A3.6 — Vertex Shader</b><br/>gl_Position = vec4((P × V × M × p).xy, 0, 1)")

        CLIP("<b>Clipping / Perspective Division</b><br/>Clip Space → NDC (w = 1)")

        VIEWPORT("<b>Viewport Transform</b><br/>NDC → Window Space")

        RS("<b>Rasterizer</b><br/>vColor 보간")

        FS("<b>Fragment Shader</b><br/>fragColor ← 보간된 Color")

        A36 --> CLIP
        CLIP --> VIEWPORT
        VIEWPORT --> RS
        RS --> FS
    end

    OUTPUT("<b>fragColor</b>")

    UMODEL --> A36
    A35 --> A36
    A37 --> VIEWPORT

    FS --> OUTPUT

    classDef blue fill:#DCEEFF,stroke:#2463A6,color:#111111,stroke-width:1.5px
    classDef green fill:#E2F5D8,stroke:#388E3C,color:#111111,stroke-width:1.5px
    classDef purple fill:#EDE0FA,stroke:#7952B3,color:#111111,stroke-width:1.5px
    classDef gray fill:#F0F0F0,stroke:#888888,color:#111111,stroke-width:1.5px

    class A34,MODEL,A36 blue
    class A33,A31,A32,FS green
    class UMODEL,A35 purple
    class A37,CLIP,VIEWPORT,RS,OUTPUT gray

    style CPU fill:none,stroke:#888888,stroke-width:1.5px,stroke-dasharray:5 5
    style GPU fill:none,stroke:#888888,stroke-width:1.5px,stroke-dasharray:5 5
```

| 과제   | 역할                     |
| ---- | ---------------------- |
| A3.1 | World → View           |
| A3.2 | View → Clip            |
| A3.3 | Camera 상태 갱신           |
| A3.4 | World 내 Object 배치      |
| A3.5 | View, Projection 행렬 전달 |
| A3.6 | MVP 좌표 변환              |
| A3.7 | Viewport 설정 및 렌더링      |

## A4 — Texture Mapping

```mermaid
flowchart TD

    subgraph CPU["C++ / CPU (Mesh 및 Texture 설정)"]
        direction TB

        MESH("<b>Mesh 생성</b><br/>Position / Color / UV")

        TEX("<b>A4.1 / A4.2 — Texture 생성</b><br/>Pixels / Filter / Wrap")

        UV("<b>UV Scale / Offset 계산</b><br/>Texture Atlas 영역 설정")

        A46("<b>A4.6 — Texture Binding</b><br/>Texture Unit 0")

        UNIFORM("<b>Uniform Upload</b><br/>Scale / Offset / Sampler / Textured<br/>uUvScale / uUvOffset / uTex / uTextured")

        TEX --> A46
        UV --> UNIFORM
    end

    subgraph GPU["GLSL / GPU (렌더링 파이프라인)"]
        direction TB

        VS("<b>A4.7a — Vertex Shader</b><br/>vUv = aUv × uUvScale + uUvOffset<br/>vColor = aColor")

        RS("<b>Rasterizer</b><br/>vColor / vUv 보간")

        FS("<b>A4.7b — Fragment Shader</b>")

        CHECK{"uTextured ?"}

        TEXTURED("<b>Texture × Color</b><br/>Texture Sampling 및 색상 결합")

        COLOR("<b>Vertex Color</b><br/>보간된 vColor 사용")

        VS --> RS
        RS --> FS
        FS --> CHECK

        CHECK -->|True| TEXTURED
        CHECK -->|False| COLOR
    end

    OUTPUT("<b>fragColor</b>")

    MESH --> VS
    UNIFORM --> VS
    UNIFORM --> CHECK
    A46 --> TEXTURED

    TEXTURED --> OUTPUT
    COLOR --> OUTPUT

    classDef blue fill:#DCEEFF,stroke:#2463A6,color:#111111,stroke-width:1.5px
    classDef green fill:#E2F5D8,stroke:#388E3C,color:#111111,stroke-width:1.5px
    classDef purple fill:#EDE0FA,stroke:#7952B3,color:#111111,stroke-width:1.5px
    classDef gray fill:#F0F0F0,stroke:#888888,color:#111111,stroke-width:1.5px

    class MESH,VS blue
    class TEX,A46,FS,CHECK,TEXTURED,COLOR green
    class UV,UNIFORM purple
    class RS,OUTPUT gray

    style CPU fill:none,stroke:#888888,stroke-width:1.5px,stroke-dasharray:5 5
    style GPU fill:none,stroke:#888888,stroke-width:1.5px,stroke-dasharray:5 5
```

| 과제    | 역할                             |
| ----- | ------------------------------ |
| A4.1  | Texture Obejct 생성 및 픽셀 데이터 업로드 |
| A4.2  | Texture Sampling 방식 설정         |
| A4.3  | Quad의 Position, Color, UV정의    |
| A4.4  | VAO와 UV Atrribute 연결           |
| A4.5  | Atlas의 특정 타일 UV 영역 계산          |
| A4.6  | Texture 바인딩 및 Uniform 전달       |
| A4.7a | UV 좌표 변환                       |
| A4.7b | Texture Sampling 및 최종 색상 계산    |

