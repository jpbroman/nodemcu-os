# OS Implementation

## Diagram
```mermaid
graph TD
  A[Task] --> B[Scheduler]
  B --> C[Context Switch]
  C --> D[HAL Timer]
  D --> E[ISR]
```

## Description
Preemptive scheduler using timer ISR and context switch. Create tasks with os_task_create(fn,arg,stack,size,priority). Start with os_start(). Tasks yield via os_yield().
