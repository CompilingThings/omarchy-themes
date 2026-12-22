local active_border_color = { colors = { "rgba(179299ff)", "rgba(df8e1dff)" }, angle = 45 }
local inactive_border_color = "rgba(ccd0dacc)"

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

-- A soft sea-green shadow under the focused window, like the shade under a breaking wave
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(17929933)",
      color_inactive = "rgba(00000000)",
    },
  },
})
