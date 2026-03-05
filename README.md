# Assignment 01

## 📂 파일 구조 (File Structure)

이 프로젝트는 크게 두 개의 폴더로 나뉩니다. 각 폴더는 독립된 요구사항을 해결하는 소스코드를 담고 있습니다.

- **`LinearDs/`** (선형 자료구조)
  - `Main.cpp`: 진입점 및 시스템 실행
  - `QueueThing.h / .cpp`: 키보드 이벤트를 임시 저장하는 큐 (직접 구현)
  - `Stack.h / .cpp`: Undo/Redo 내역을 저장하는 스택 (직접 구현)
  - `UndoSystem.h / .cpp`: 큐와 스택을 연동하여 A~E 입력, undo, redo, show 명령어 대응 로직 처리

- **`NonLinearDs/`** (비선형 자료구조)
  - `Main.cpp`: 진입점 및 시스템 실행
  - `PlayerInfo.h`: 이름, 점수를 보관하는 데이터 구조
  - `Tree.h / .cpp`: 이름 기준 탐색, 노드 삽입 및 삭제, 순회를 직접 구현한 이진 탐색 트리 (BST)
  - `RankSystem.h / .cpp`: CSV 파일 파싱 및 insert, delete, find, top 명령어 입력 루프 처리
  - `data.csv`: 초기 더미 트리 구성을 위해 사용되는 플레이어 데이터 파일

## 🤖 AI 활용 내역 (Usage of AI)

본 과제의 핵심적인 주요 로직(큐, 스택, 트리 직접 구현 등)은 스스로 작성하고 구조화 하였으나, 일부 반복 작업과 포맷팅에서 생산성을 높이고자 최소한의 한도로 AI 도구(LLM)의 보조를 활용했습니다. 주요 활용 범위는 다음과 같습니다.

1. **테스트 데이터 생성 (Data Generation):** 트리를 테스트하기 위해 필요한 CSV 더미 데이터(`data.csv`)를 자동으로 생성.
2. **코드 스타일 포맷팅 (Code Formatting):** 모든 블록(`if`, `while`, 함수 등)의 중괄호(`{`) 위치를 다음 라인으로 내리는 Allman 스타일로 일괄 변경.
3. **네이밍 컨벤션 교정 (Naming Correction):** 폴더명, 파일명, 함수 및 클래스명을 파스칼 케이스(PascalCase) 형식으로 일괄 치환하고 변수명의 일관성 유지.
4. **주석 작성 (Docstring Generation):** 가독성을 위해 작성한 각 함수의 역할 및 시그니처 설명(Docstring 및 단일 라인 주석) 문구를 간결하게 다듬고 생성함.
