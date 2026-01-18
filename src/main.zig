const std = @import("std");

pub fn main() !void {
    // Prints to stderr, ignoring potential errors.
    var gpa = std.heap.GeneralPurposeAllocator(.{}){};
    defer _ = gpa.deinit();
    //const allocator = gpa.allocator();
    var dir = try std.fs.cwd().openDir(".", .{.iterate=true});
    defer dir.close();
    var cwd = dir.iterate();
    while (try cwd.next()) |entry| {
        std.debug.print("{s}\n", .{entry.name});
    }
}
