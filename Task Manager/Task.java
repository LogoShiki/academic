import java.time.LocalDate;

final class Task {
    enum Priority { HIGH, MEDIUM, LOW }

    final long id;
    final String title;
    final LocalDate deadline;
    final Priority priority;
    final boolean completed;

    Task(long id, String title, LocalDate deadline, Priority priority, boolean completed) {
        this.id = id;
        this.title = title;
        this.deadline = deadline;
        this.priority = priority;
        this.completed = completed;
    }

    Task markCompleted() {
        return new Task(id, title, deadline, priority, true);
    }
}
