import java.io.IOException;
import java.nio.file.AtomicMoveNotSupportedException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardCopyOption;
import java.time.DateTimeException;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

final class FileManager {
    private final Path file;

    FileManager(Path file) {
        this.file = file.toAbsolutePath();
    }

    List<Task> load() throws IOException {
        List<Task> tasks = new ArrayList<>();
        if (Files.notExists(file)) {
            return tasks;
        }

        Set<Long> ids = new HashSet<>();
        int lineNumber = 0;
        for (String line : Files.readAllLines(file)) {
            lineNumber++;
            try {
                // Keep the title in the final field so it can contain tabs.
                String[] fields = line.split("\t", 5);
                if (fields.length != 5 || fields[4].isBlank()
                        || !(fields[3].equals("true") || fields[3].equals("false"))) {
                    throw new IllegalArgumentException("Invalid task fields");
                }
                long id = Long.parseLong(fields[0]);
                if (id <= 0 || !ids.add(id)) {
                    throw new IllegalArgumentException("Invalid or duplicate task ID");
                }
                tasks.add(new Task(id, fields[4], LocalDate.parse(fields[1]),
                        Task.Priority.valueOf(fields[2]), Boolean.parseBoolean(fields[3])));
            } catch (IllegalArgumentException | DateTimeException e) {
                throw new IOException("Invalid task data on line " + lineNumber + " of tasks.tsv", e);
            }
        }
        return tasks;
    }

    void save(List<Task> tasks) throws IOException {
        List<String> lines = new ArrayList<>();
        for (Task task : tasks) {
            lines.add(task.id + "\t" + task.deadline + "\t" + task.priority
                    + "\t" + task.completed + "\t" + task.title);
        }

        // Write the complete snapshot before replacing the previous file.
        Path temporaryFile = Files.createTempFile(file.getParent(), "tasks-", ".tmp");
        try {
            Files.write(temporaryFile, lines);
            try {
                Files.move(temporaryFile, file, StandardCopyOption.ATOMIC_MOVE,
                        StandardCopyOption.REPLACE_EXISTING);
            } catch (AtomicMoveNotSupportedException e) {
                Files.move(temporaryFile, file, StandardCopyOption.REPLACE_EXISTING);
            }
        } finally {
            Files.deleteIfExists(temporaryFile);
        }
    }
}
