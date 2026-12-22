local active_border_color = { colors = { "rgba(c9a554ff)", "rgba(5f875fff)" }, angle = 45 }
local inactive_border_color = "rgba(2c2c2ccc)"

hl.config({
  general = {
    col = {
      active_border = active_border_color,
      inactive_border = inactive_border_color,
    },
  },

  group = {
    col = {
      border_active = active_border_color,
      border_inactive = inactive_border_color,
    },
  },
})

-- A faint amber glow round the focused window, like a warm valve
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(c9a55433)",
      color_inactive = "rgba(00000000)",
    },
  },
})
