local root = vim.fn.fnamemodify(debug.getinfo(1, "S").source:sub(2), ":p:h")
local server = root .. "/build/elcs"

vim.opt.runtimepath:prepend(root .. "/elc_vim")

vim.filetype.add({
    extension = {
        elc = "elc",
    },
})

vim.api.nvim_create_autocmd("FileType", {
    pattern = "elc",
    callback = function()
        vim.bo.commentstring = "// %s"
    end,
})

vim.lsp.config("elc", {
    cmd = { server },
    cmd_env = {
        ELCL_PATH = root .. "/elc_library",
    },
    filetypes = { "elc" },
    root_markers = { ".nvim.lua" },
})

if vim.fn.executable(server) == 1 then
    vim.lsp.enable("elc")
else
    vim.notify("elc lsp not built yet: " .. server, vim.log.levels.WARN)
end
