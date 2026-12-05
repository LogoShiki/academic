import java.io.Console;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Path;
import java.time.LocalDate;
import java.time.format.DateTimeParseException;
import java.util.List;
import java.util.NoSuchElementException;
import java.util.Scanner;

public class Main {
    public static void main(String[] args) {
        Console console = System.console();
        try (Scanner input = console == null
                ? new Scanner(System.in, StandardCharsets.UTF_8)
                : new Scanner(console.reader())) {
            TaskManager manager = new TaskManager(new FileManager(Path.of("tasks.tsv")));
            runMenu(input, manager);
        } catch (IOException e) {
            System.err.println("Could not load tasks. " + e.getMessage());
            System.exit(1);
        } catch (NoSuchElementException e) {
            System.out.println("\nInput closed. Goodbye!");
        }
    }

    private static void runMenu(Scanner input, TaskManager manager) {
        while (true) {
            System.out.println("\n===== STUDENT TASK MANAGER =====");
            System.out.println("1. Add a task");
            System.out.println("2. View all tasks");
            System.out.println("3. Complete a task");
            System.out.println("4. Delete a task");
            System.out.println("5. Exit");

            try {
                switch (read(input, "Enter your choice: ")) {
                    case "1":
                        addTask(input, manager);
                        break;
                    case "2":
                        showTasks(manager.list());
                        break;
                    case "3":
                        long completeId = readId(input);
                        System.out.println(manager.complete(completeId)
                                ? "Task marked complete." : "Task ID not found.");
                        break;
                    case "4":
                        long deleteId = readId(input);
                        System.out.println(manager.delete(deleteId)
                                ? "Task deleted." : "Task ID not found.");
                        break;
                    case "5":
                        System.out.println("Goodbye!");
                        return;
                    default:
                        System.out.println("Choose a number from 1 to 5.");
                }
            } catch (DateTimeParseException e) {
                System.out.println("Enter a valid calendar date in YYYY-MM-DD format.");
            } catch (IllegalArgumentException e) {
                System.out.println(e.getMessage());
            } catch (IOException e) {
                System.out.println("Could not save the change. " + e.getMessage());
            }
        }
    }

    private static void addTask(Scanner input, TaskManager manager) throws IOException {
        String title = read(input, "Task title: ");
        if (title.isBlank()) {
            throw new IllegalArgumentException("Task title cannot be blank.");
        }

        String dateText = read(input, "Deadline (YYYY-MM-DD): ");
        if (!dateText.matches("[0-9]{4}-[0-9]{2}-[0-9]{2}") || dateText.startsWith("0000")) {
            throw new IllegalArgumentException("Enter a valid calendar date in YYYY-MM-DD format.");
        }
        LocalDate deadline = LocalDate.parse(dateText);

        String choice = read(input, "Priority (1 = High, 2 = Medium, 3 = Low): ");
        Task.Priority priority;
        switch (choice) {
            case "1": priority = Task.Priority.HIGH; break;
            case "2": priority = Task.Priority.MEDIUM; break;
            case "3": priority = Task.Priority.LOW; break;
            default: throw new IllegalArgumentException("Choose priority 1, 2, or 3.");
        }

        System.out.println("Added task #" + manager.add(title, deadline, priority) + ".");
    }

    private static void showTasks(List<Task> tasks) {
        if (tasks.isEmpty()) {
            System.out.println("No tasks yet.");
            return;
        }

        for (Task task : tasks) {
            System.out.println();
            System.out.println("ID: " + task.id);
            System.out.println("Task: " + task.title);
            System.out.println("Deadline: " + task.deadline);
            System.out.println("Priority: " + task.priority);
            System.out.println("Status: " + (task.completed ? "Completed" : "Pending"));
        }
    }

    private static long readId(Scanner input) {
        String value = read(input, "Task ID: ");
        try {
            long id = Long.parseLong(value);
            if (id > 0) {
                return id;
            }
        } catch (NumberFormatException e) {
            // Use the same message for text, numbers out of range, and nonpositive IDs.
        }
        throw new IllegalArgumentException("Enter a positive whole-number task ID.");
    }

    private static String read(Scanner input, String prompt) {
        System.out.print(prompt);
        return input.nextLine().strip();
    }
}
