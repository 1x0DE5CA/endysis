# endysis

> Ecdysis /ˈɛkdɪsɪs,ɛkˈdʌɪsɪs/ -  
> The process of shedding the old skin (in reptiles) or casting off the outer cuticle (in insects and other arthropods).

Similarly, endysis (greek en- , dysis- ) would be the process of growing (obtaining) a... shell.  
Endysis is an embedded command dispatch framework, so a shell or a REPL.

## About
This project demonstrates a commitment to robust, maintainable, and testable embedded software design. The core functionality, including command parsing and dispatching logic, was implemented using Test-Driven Development (TDD) and structured around the Strategy Pattern for easy extension. The architecture enforces separation of concerns via a Hardware Abstraction Layer (HAL) contract. To prove the long-term maintainability, a custom CMock/CMake pipeline was established, allowing for complete unit testing of the execution logic off-target by mocking the hardware interface.