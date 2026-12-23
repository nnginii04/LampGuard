# LampGuard: 램프 제어기 미니 ECU와 3단계 검증

작은 차량 램프 제어기를 C로 만들고, 같은 코드를 단위 테스트, SIL, HIL로 검증하는 개인 프로젝트입니다.

## 현재 상태

| 항목 | 상태 |
| --- | --- |
| 요구사항 명세 | 초안 20개, 검토 중 |
| 전조등 (수동, 자동) | 로직과 단위 테스트 완료 |
| 통신 두절 Fail-Safe | 판정과 전조등 동작까지 완료 |
| 방향지시등, 고장 판정, 진단 | 예정 |
| SIL, HIL | 예정 |

## 실행

```sh
make test      # 단위 테스트
make coverage  # 구문과 분기 커버리지 (GCC와 gcov 필요)
```

## 구성

- `app/`: 하드웨어에 의존하지 않는 애플리케이션 코드
- `test/`: 단위 테스트. 테스트 이름에 요구사항 ID가 들어 있습니다.
- `docs/requirements.md`: 요구사항 명세
- `docs/decisions.md`: 설계 결정과 이유
- `third_party/unity/`: 테스트 프레임워크 [Unity](https://github.com/ThrowTheSwitch/Unity) v2.6.1 (MIT)

공부한 개념과 진행 기록은 [Wiki](https://github.com/nnginii04/LampGuard/wiki)에 있습니다.
