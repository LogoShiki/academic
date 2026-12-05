import java.io.IOException;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;

final class TaskManager {
    private final FileManager storage;
    private List<Task> tasks;

    TaskManager(FileManager storage) throws IOException {
        this.storage = storage;
        tasks = storage.load();
    }

    long add(String title, LocalDate deadline, Task.Priority priority) throws IOException {
        long largestId = 0;
        for (Task task : tasks) {
            largestId = Math.max(largestId, task.id);
        }
        if (largestId == Long.MAX_VALUE) {
            throw new IOException("No more task IDs are available.");
        }
        long id = largestId + 1;
        List<Task> updated = new ArrayList<>(tasks);
        updated.add(new Task(id, title, deadline, priority, false));
        save(updated);
        return id;
    }

    List<Task> list() {
        List<Task> sorted = new ArrayList<>(tasks);
        sorted.sort(Comparator.comparing((Task task) -> task.deadline)
                .thenComparing(task -> task.priority)
                .thenComparingLong(task -> task.id));
        return sorted;
    }

    boolean complete(long id) throws IOException {
        int index = findIndex(id);
        if (index == -1) {
            return false;
        }
        if (!tasks.get(index).completed) {
            List<Task> updated = new ArrayList<>(tasks);
            updated.set(index, updated.get(index).markCompleted());
            save(updated);
        }
        return true;
    }

    boolean delete(long id) throws IOException {
        int index = findIndex(id);
        if (index == -1) {
            return false;
        }
        List<Task> updated = new ArrayList<>(tasks);
        updated.remove(index);
        save(updated);
        return true;
    }

    private int findIndex(long id) {
        for (int index = 0; index < tasks.size(); index++) {
            if (tasks.get(index).id == id) {
                return index;
            }
        }
        return -1;
    }

    private void save(List<Task> updated) throws IOException {
        storage.save(updated);
        tasks = updated;
    }
}
